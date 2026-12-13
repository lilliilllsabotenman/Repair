// Fill out your copyright notice in the Description page of Project Settings.


#include "Tracking/ObjectTracker.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/GameViewportSubsystem.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Animation/WidgetAnimation.h"

void UObjectTracker::RegisterTarget(UObject* Key, TSubclassOf<UUserWidget> MarkerWidgetClass, UWorld* World)
{
	if (!Key || !MarkerWidgetClass)
	{
		return;
	}
	if (MarkerWidgets.Contains(Key)) return;

	if (UUserWidget* Marker = AcquireMarker(MarkerWidgetClass, World))
	{
		MarkerWidgets.Add(Key, Marker);
	}
}

UUserWidget* UObjectTracker::AcquireMarker(TSubclassOf<UUserWidget> MarkerWidgetClass, UWorld* World)
{
	// 解除済みの個体が残っていれば作り直さない。ビューポートには載ったままなので
	// AddToViewportもスロット設定も不要で、見た目の初期化だけで復帰できる
	if (FMarkerWidgetPool* Pool = IdlePools.Find(MarkerWidgetClass))
	{
		while (Pool->Idle.Num() > 0)
		{
			UUserWidget* Reused = Pool->Idle.Pop(EAllowShrinking::No);
			if (!IsValid(Reused)) continue;

			ResetMarkerVisualState(Reused);
			return Reused;
		}
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	if (!PC)
	{
		return nullptr;
	}

	UUserWidget* Marker = CreateWidget<UUserWidget>(PC, MarkerWidgetClass);
	if (!Marker)
	{
		return nullptr;
	}

	Marker->AddToViewport();

	// SetPositionInViewportは左上基準、SetRenderScaleは中心基準でズレるため、位置基準もWidget中心に揃える
	// (UE5.7ではAddToViewportはUGameViewportSubsystem管理になっており、UCanvasPanelSlotへはキャストできない)
	if (UGameViewportSubsystem* ViewportSubsystem = UGameViewportSubsystem::Get(World))
	{
		FGameViewportWidgetSlot MarkerSlot = ViewportSubsystem->GetWidgetSlot(Marker);
		MarkerSlot.Alignment = FVector2D(0.5f, 0.5f);
		ViewportSubsystem->SetWidgetSlot(Marker, MarkerSlot);
	}

	ResetMarkerVisualState(Marker);
	return Marker;
}

void UObjectTracker::ResetMarkerVisualState(UUserWidget* Marker)
{
	if (!Marker) return;

	Marker->StopAllAnimations();
	Marker->SetRenderScale(FVector2D(1.0f, 1.0f));
	Marker->SetRenderTransformAngle(0.0f);

	// 位置が決まるのは最初のUpdatePosition以降なので、それまでは出さない
	// (出したままだと復帰直後の1フレームだけ前回位置に見えてしまう)
	Marker->SetVisibility(ESlateVisibility::Hidden);
}

void UObjectTracker::UnregisterTarget(UObject* Key)
{
	UUserWidget* Marker = nullptr;
	if (MarkerWidgets.RemoveAndCopyValue(Key, Marker) && IsValid(Marker))
	{
		// ビューポートからは外さずCollapsedにする。Collapsedはレイアウト・描画の
		// 両方から外れるので、滞留していてもコストはほぼ無い
		Marker->StopAllAnimations();
		Marker->SetVisibility(ESlateVisibility::Collapsed);

		FMarkerWidgetPool& Pool = IdlePools.FindOrAdd(Marker->GetClass());
		if (Pool.Idle.Num() < MaxIdlePerClass)
		{
			Pool.Idle.Add(Marker);
		}
		else
		{
			Marker->RemoveFromParent();
		}
	}

	ScreenPositions.Remove(Key);
}

void UObjectTracker::ReleaseAll()
{
	for (const TPair<UObject*, UUserWidget*>& Pair : MarkerWidgets)
	{
		if (IsValid(Pair.Value))
		{
			Pair.Value->RemoveFromParent();
		}
	}
	MarkerWidgets.Empty();
	ScreenPositions.Empty();

	for (TPair<TSubclassOf<UUserWidget>, FMarkerWidgetPool>& Pair : IdlePools)
	{
		for (UUserWidget* Marker : Pair.Value.Idle)
		{
			if (IsValid(Marker))
			{
				Marker->RemoveFromParent();
			}
		}
	}
	IdlePools.Empty();
}

void UObjectTracker::UpdatePosition(UObject* Key, const FVector& WorldLocation, UWorld* World)
{
	UUserWidget** Found = MarkerWidgets.Find(Key);
	if (!Found) return;

	UUserWidget* Marker = *Found;

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	if (!PC) return;

	FVector2D ScreenPosition;
	if (UGameplayStatics::ProjectWorldToScreen(PC, WorldLocation, ScreenPosition))
	{
		ScreenPositions.Add(Key, ScreenPosition);
		Marker->SetPositionInViewport(ScreenPosition);
		Marker->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Marker->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UObjectTracker::ApplyDistanceScale(UObject* Key, const FVector& WorldLocation, const FDistanceScaleSettings& ScaleSettings, UWorld* World)
{
	UUserWidget** Found = MarkerWidgets.Find(Key);
	if (!Found) return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	if (!PC || !PC->PlayerCameraManager) return;

	// 距離が近いほど大きく、遠いほど小さく表示する
	const float Distance = FVector::Dist(PC->PlayerCameraManager->GetCameraLocation(), WorldLocation);
	const float Alpha = FMath::Clamp(FMath::GetRangePct(ScaleSettings.MinDistance, ScaleSettings.MaxDistance, Distance), 0.0f, 1.0f);
	const float Scale = FMath::Lerp(ScaleSettings.MaxScale, ScaleSettings.MinScale, Alpha);
	(*Found)->SetRenderScale(FVector2D(Scale, Scale));
}

void UObjectTracker::UpdateDirectionalPosition(UObject* Key, const FVector& WorldLocation, UWorld* World, float EdgeMargin)
{
	UUserWidget** Found = MarkerWidgets.Find(Key);
	if (!Found) return;

	UUserWidget* Marker = *Found;

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	if (!PC || !PC->PlayerCameraManager) return;

	const FVector CameraLocation = PC->PlayerCameraManager->GetCameraLocation();
	const FRotator CameraRotation = PC->PlayerCameraManager->GetCameraRotation();
	const FVector ToTarget = WorldLocation - CameraLocation;

	if (ToTarget.IsNearlyZero())
	{
		return;
	}

	const FVector2D ViewportSize = UWidgetLayoutLibrary::GetViewportSize(World);
	const FVector2D ScreenCenter = ViewportSize * 0.5f;

	// bOnScreenの短絡評価でProjectWorldToScreen成功時しか読まないが、
	// コンパイラからは未初期化に見えるため明示的に初期化する
	FVector2D ScreenPosition = FVector2D::ZeroVector;
	const bool bInFront = FVector::DotProduct(CameraRotation.Vector(), ToTarget) > 0.0f;
	const bool bOnScreen = bInFront
		&& UGameplayStatics::ProjectWorldToScreen(PC, WorldLocation, ScreenPosition)
		&& ScreenPosition.X >= 0.0f && ScreenPosition.X <= ViewportSize.X
		&& ScreenPosition.Y >= 0.0f && ScreenPosition.Y <= ViewportSize.Y;

	if (bOnScreen)
	{
		Marker->SetPositionInViewport(ScreenPosition);
		Marker->SetRenderTransformAngle(0.0f);
		Marker->SetVisibility(ESlateVisibility::Visible);
		return;
	}

	// 画面外/背後: カメラのローカル空間(X=前, Y=右, Z=上)でターゲット方向を求める。
	// 背後にある場合はYを反転させることで、矢印が画面端を正しい向きで回り込む
	FVector LocalDir = CameraRotation.UnrotateVector(ToTarget.GetSafeNormal());
	if (LocalDir.X < 0.0f)
	{
		LocalDir.Y = -LocalDir.Y;
	}

	// スクリーン空間の方向ベクトル(画面はYが下向きプラスなので、上方向のZは反転して使う)
	FVector2D Direction(LocalDir.Y, -LocalDir.Z);
	if (Direction.IsNearlyZero())
	{
		Direction = FVector2D(0.0f, -1.0f);
	}
	Direction.Normalize();

	// 画面中心からDirection方向へ伸ばした直線と、マージンを引いた矩形との交点を求める
	const FVector2D HalfSize = ScreenCenter - FVector2D(EdgeMargin, EdgeMargin);
	const float ScaleX = HalfSize.X / FMath::Max(FMath::Abs(Direction.X), KINDA_SMALL_NUMBER);
	const float ScaleY = HalfSize.Y / FMath::Max(FMath::Abs(Direction.Y), KINDA_SMALL_NUMBER);
	const float ClampScale = FMath::Min(ScaleX, ScaleY);

	const FVector2D ClampedPosition = ScreenCenter + Direction * ClampScale;

	Marker->SetPositionInViewport(ClampedPosition);

	// 矢印画像は「正面(0度)=上向き」を前提。時計回りが正の角度になる
	const float AngleDegrees = FMath::RadiansToDegrees(FMath::Atan2(Direction.X, -Direction.Y));
	Marker->SetRenderTransformAngle(AngleDegrees);
	Marker->SetVisibility(ESlateVisibility::Visible);
}

void UObjectTracker::PlayAppearAnimation(UObject* Key)
{
	UUserWidget** Found = MarkerWidgets.Find(Key);
	if (!Found) return;

	UUserWidget* Marker = *Found;

	const UWidgetBlueprintGeneratedClass* WidgetClass = Cast<UWidgetBlueprintGeneratedClass>(Marker->GetClass());
	if (!WidgetClass) return;

	// BPコンパイル時にAnimationはコピーされ名前へ"_INST"が付与されるため、前方一致で判定する
	for (UWidgetAnimation* Animation : WidgetClass->Animations)
	{
		if (Animation && Animation->GetName().StartsWith(TEXT("Appear")))
		{
			// NumLoopsToPlay=0で無限ループ再生
			Marker->PlayAnimation(Animation, 0.0f, 0);
			break;
		}
	}
}

// HookGuideFinder.cpp

#include "Rope/HookGuideFinder.h"
#include "Rope/HookGuide.h"
#include "Engine/World.h"

bool HookGuideFinder::FindHookTarget(
	UWorld* World,
	const FVector& RayOrigin,
	const FVector& ForwardDirection,
	AActor* IgnoreActor,
	const FRopeSettings& Settings,
	FVector& OutTargetPosition)
{
	if (!World) return false;

	FCollisionQueryParams Params;
	if (IgnoreActor)
	{
		Params.AddIgnoredActor(IgnoreActor);
	}

	const FVector Forward = ForwardDirection.GetSafeNormal();

	// 正面レイ
	FHitResult ForwardHit;
	const bool bForwardHit = World->LineTraceSingleByChannel(
		ForwardHit, RayOrigin, RayOrigin + Forward * Settings.MaxRopeLength, ECC_Visibility, Params);

	if (bForwardHit && Cast<AHookGuide>(ForwardHit.GetActor()))
	{
		OutTargetPosition = ForwardHit.GetActor()->GetActorLocation();
		return true;
	}

	// 正面が外れていても、円錐角内かつ視線の通るHookGuideのうち正面に一番近いものにスナップする。
	// ただしあくまでアシストなので、正面レイが手前の何かに当たっている場合はその距離より遠いGuideには割り込ませない。
	const float MaxAngleRad = FMath::DegreesToRadians(Settings.HookAssistSpreadAngle);
	const float MaxCandidateDistance = bForwardHit
		? FVector::Dist(RayOrigin, ForwardHit.ImpactPoint)
		: Settings.MaxRopeLength;

	// 遮蔽チェックは候補1個につきレイ1本かかるので、先に角度と距離だけで絞り込む。
	// そのうえで正面に近い順に並べ、最初に視線が通ったところで打ち切る(結果は総当たりと同じ)
	TArray<TPair<float, AActor*>> Candidates;
	for (const TWeakObjectPtr<AHookGuide>& GuidePtr : AHookGuide::GetAll())
	{
		AActor* GuideActor = GuidePtr.Get();
		if (!GuideActor || GuideActor == IgnoreActor || GuideActor->GetWorld() != World) continue;

		const FVector ToGuide = GuideActor->GetActorLocation() - RayOrigin;
		const float Distance = ToGuide.Size();
		if (Distance < KINDA_SMALL_NUMBER || Distance > MaxCandidateDistance) continue;

		const FVector Direction = ToGuide / Distance;
		const float AngleRad = FMath::Acos(FMath::Clamp(FVector::DotProduct(Forward, Direction), -1.f, 1.f));
		if (AngleRad > MaxAngleRad) continue;

		Candidates.Emplace(AngleRad, GuideActor);
	}

	Candidates.Sort([](const TPair<float, AActor*>& A, const TPair<float, AActor*>& B)
	{
		return A.Key < B.Key;
	});

	for (const TPair<float, AActor*>& Candidate : Candidates)
	{
		AActor* GuideActor = Candidate.Value;

		// 障害物に遮られていないか確認する(対象自身に当たった場合はOK)
		FHitResult VisibilityHit;
		const bool bBlocked = World->LineTraceSingleByChannel(
			VisibilityHit, RayOrigin, GuideActor->GetActorLocation(), ECC_Visibility, Params);
		if (bBlocked && VisibilityHit.GetActor() != GuideActor) continue;

		OutTargetPosition = GuideActor->GetActorLocation();
		return true;
	}

	// HookGuideは見つからなかった。正面レイの素のヒット点にフォールバック
	if (bForwardHit)
	{
		OutTargetPosition = ForwardHit.ImpactPoint;
		return true;
	}

	return false;
}

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Character/MyCharacter.h"
#include "InputGuideWidget.generated.h"

class UWidget;

// Designer上のWidget名(WidgetName)と、それを表示する状態一覧の対応。
// TMapの値にTArrayを直接持たせられない(ネストコンテナ非対応)ため、TArray<構造体>で管理する。
USTRUCT(BlueprintType)
struct FInputGuideBinding
{
	GENERATED_BODY()

	// Designerでこの名前を付けたImage/TextBlock等が対象になる
	UPROPERTY(EditAnywhere, Category = "InputGuide")
	FName WidgetName;

	UPROPERTY(EditAnywhere, Category = "InputGuide")
	TArray<PlayerRopeState> VisibleStates;
};

// Apex風のキー入力ガイド。1枚のCanvasにベタ置きしたImage/TextをBindingsの名前で紐付け、
// オーナーキャラクターのRopeStateに応じてまとめて表示/非表示を切り替える。
UCLASS(abstract)
class SPACEGAMEPROJECT_API UInputGuideWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	// Designerで配置したWidgetの名前と表示条件をここで対応付ける
	UPROPERTY(EditAnywhere, Category = "InputGuide")
	TArray<FInputGuideBinding> Bindings;

	// RopeStateによる自動判定とは別に、BP側から任意のタイミングで個別Widgetの表示/非表示を切り替える
	UFUNCTION(BlueprintCallable, Category = "InputGuide")
	void SetWidgetVisible(FName WidgetName, bool bVisible);

protected:

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:

	// NativeConstructでBindingsのWidgetNameから解決した実体をキャッシュ
	UPROPERTY()
	TMap<FName, UWidget*> ResolvedWidgets;

	PlayerRopeState LastAppliedState = PlayerRopeState::Ground;
	bool bHasAppliedOnce = false;

	void RefreshVisibility(PlayerRopeState CurrentState);
};

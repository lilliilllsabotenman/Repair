// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/InputGuideWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "SpaceGameProject.h"

void UInputGuideWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (!WidgetTree) return;

	for (const FInputGuideBinding& Binding : Bindings)
	{
		UWidget* Found = WidgetTree->FindWidget(Binding.WidgetName);
		if (!Found)
		{
			// WidgetNameの綴りミスをここで検知できるようにログを出す
			UE_LOG(LogSpaceGameProject, Warning, TEXT("InputGuideWidget: WidgetName '%s' がWidgetTree内に見つかりません"), *Binding.WidgetName.ToString());
			continue;
		}

		ResolvedWidgets.Add(Binding.WidgetName, Found);
	}
}

void UInputGuideWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	AMyCharacter* OwnerCharacter = GetOwningPlayerPawn<AMyCharacter>();
	if (!OwnerCharacter) return;

	const PlayerRopeState CurrentState = OwnerCharacter->GetPlayerRopeState();

	if (!bHasAppliedOnce || CurrentState != LastAppliedState)
	{
		RefreshVisibility(CurrentState);
		LastAppliedState = CurrentState;
		bHasAppliedOnce = true;
	}
}

void UInputGuideWidget::SetWidgetVisible(FName WidgetName, bool bVisible)
{
	if (!WidgetTree) return;

	UWidget* Found = WidgetTree->FindWidget(WidgetName);
	if (!Found) return;

	Found->SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}

void UInputGuideWidget::RefreshVisibility(PlayerRopeState CurrentState)
{
	for (const FInputGuideBinding& Binding : Bindings)
	{
		UWidget* const* Found = ResolvedWidgets.Find(Binding.WidgetName);
		if (!Found || !*Found) continue;

		const bool bShouldShow = Binding.VisibleStates.Contains(CurrentState);
		(*Found)->SetVisibility(bShouldShow ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}
}

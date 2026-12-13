// Fill out your copyright notice in the Description page of Project Settings.

#include "Rope/HookGuideTrackerComponent.h"
#include "Rope/HookGuide.h"
#include "Character/MyCharacter.h"

UHookGuideTrackerComponent::UHookGuideTrackerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UHookGuideTrackerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AMyCharacter* OwnerCharacter = Cast<AMyCharacter>(GetOwner()))
	{
		Tracker = OwnerCharacter->GetObjectTracker();
	}
}

void UHookGuideTrackerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bMarkersCreated)
	{
		// HookGuideはBeginPlayで自己登録済み。全Tickは初回Tickより後に来ないので、ここで揃っている
		HookGuideObjects.Reset();
		for (const TWeakObjectPtr<AHookGuide>& GuidePtr : AHookGuide::GetAll())
		{
			AHookGuide* Guide = GuidePtr.Get();
			if (Guide && Guide->GetWorld() == GetWorld())
			{
				HookGuideObjects.Add(Guide);
			}
		}

		CreateMarkerWidgets();
		bMarkersCreated = true;
	}

	UpdateHookGuideScreenPositions();
}

void UHookGuideTrackerComponent::CreateMarkerWidgets()
{
	if (!Tracker) return;

	for (AHookGuide* Guide : HookGuideObjects)
	{
		if (!Guide) continue;

		Tracker->RegisterTarget(Guide, MarkerWidgetClass, GetWorld());
	}
}

void UHookGuideTrackerComponent::UpdateHookGuideScreenPositions()
{
	if (!Tracker) return;

	for (int32 Index = HookGuideObjects.Num() - 1; Index >= 0; --Index)
	{
		AHookGuide* Guide = HookGuideObjects[Index];

		// 破棄されたGuideはIsValidでしか検知できない(GCがポインタをnullにするのはこの後なので、生ポインタのnullチェックでは間に合わない)
		if (!IsValid(Guide))
		{
			Tracker->UnregisterTarget(Guide);
			HookGuideObjects.RemoveAt(Index);
			continue;
		}

		const FVector Location = Guide->GetActorLocation();
		Tracker->UpdatePosition(Guide, Location, GetWorld());
		Tracker->ApplyDistanceScale(Guide, Location, ScaleSettings, GetWorld());
	}
}

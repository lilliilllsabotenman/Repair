// Fill out your copyright notice in the Description page of Project Settings.

#include "Tracking/GenericObjectTrackerComponent.h"
#include "Character/MyCharacter.h"
#include "Tracking/TrackerKey.h"
#include "Tracking/TrackableComponent.h"
#include "SpaceGameProject.h"

UGenericObjectTrackerComponent::UGenericObjectTrackerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGenericObjectTrackerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AMyCharacter* OwnerCharacter = Cast<AMyCharacter>(GetOwner()))
	{
		Tracker = OwnerCharacter->GetObjectTracker();
	}

	ReinitializeTracking();
}

void UGenericObjectTrackerComponent::ReinitializeTracking()
{
	if (Tracker)
	{
		for (AActor* TargetActor : TargetActors)
		{
			if (TargetActor)
			{
				Tracker->UnregisterTarget(TargetActor);
			}
		}
	}

	TargetActors.SetNum(TrackTargets.Num());
	for (int32 Index = 0; Index < TrackTargets.Num(); ++Index)
	{
		const FObjectTrackerEntry& Entry = TrackTargets[Index];
		AActor* TargetActor = UTrackableComponent::FindActorByKey(GetWorld(), Entry.TargetKey);
		TargetActors[Index] = TargetActor;

		if (!TargetActor)
		{
			UE_LOG(LogSpaceGameProject, Error, TEXT("GenericObjectTrackerComponent: no TrackableComponent found matching TargetKey"));
			continue;
		}

		if (Tracker)
		{
			Tracker->RegisterTarget(TargetActor, Entry.MarkerWidgetClass, GetWorld());
			Tracker->PlayAppearAnimation(TargetActor);
		}
	}
}

void UGenericObjectTrackerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!Tracker) return;

	for (int32 Index = 0; Index < TargetActors.Num(); ++Index)
	{
		AActor* TargetActor = TargetActors[Index];
		if (!TargetActor) continue;

		// 破棄されたActorはIsValidでしか検知できない(GCがポインタをnullにするのはこの後なので、生ポインタのnullチェックでは間に合わない)
		// TrackableComponentだけが外れた場合もActor自体は生きているため、コンポーネントの有無も見る
		if (!IsValid(TargetActor) || !TargetActor->FindComponentByClass<UTrackableComponent>())
		{
			Tracker->UnregisterTarget(TargetActor);
			TargetActors[Index] = nullptr;
			continue;
		}

		const FVector Location = TargetActor->GetActorLocation();
		Tracker->UpdatePosition(TargetActor, Location, GetWorld());
		Tracker->ApplyDistanceScale(TargetActor, Location, TrackTargets[Index].ScaleSettings, GetWorld());
	}
}

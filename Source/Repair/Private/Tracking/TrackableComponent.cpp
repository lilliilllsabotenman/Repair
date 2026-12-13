// Fill out your copyright notice in the Description page of Project Settings.

#include "Tracking/TrackableComponent.h"
#include "Engine/World.h"

TArray<TWeakObjectPtr<UTrackableComponent>> UTrackableComponent::Registry;

void UTrackableComponent::OnRegister()
{
	Super::OnRegister();

	// OnRegisterはエディタのプレビューワールドやCDO構築でも呼ばれるため、
	// 実ゲームワールドのインスタンスだけを登録対象にする
	const UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld()) return;

	Registry.AddUnique(this);
}

void UTrackableComponent::OnUnregister()
{
	// 自分を外すついでに、EndPlayを通らず消えた分の無効エントリもここで掃除する
	Registry.RemoveAllSwap([this](const TWeakObjectPtr<UTrackableComponent>& Entry)
	{
		return !Entry.IsValid() || Entry.Get() == this;
	});

	Super::OnUnregister();
}

AActor* UTrackableComponent::FindActorByKey(const UWorld* World, const UTrackerKey* InKey)
{
	if (!World || !InKey) return nullptr;

	for (int32 Index = Registry.Num() - 1; Index >= 0; --Index)
	{
		UTrackableComponent* Trackable = Registry[Index].Get();
		if (!Trackable)
		{
			Registry.RemoveAtSwap(Index);
			continue;
		}

		if (Trackable->Key != InKey) continue;

		// PIEの多重ワールドで他ワールドのアクターを拾わないようWorldも照合する
		AActor* Owner = Trackable->GetOwner();
		if (!IsValid(Owner) || Owner->GetWorld() != World) continue;

		return Owner;
	}

	return nullptr;
}

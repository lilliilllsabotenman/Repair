// Fill out your copyright notice in the Description page of Project Settings.


#include "Rope/HookGuide.h"

TArray<TWeakObjectPtr<AHookGuide>> AHookGuide::Registry;

// Sets default values
AHookGuide::AHookGuide()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

// Called when the game starts or when spawned
void AHookGuide::BeginPlay()
{
	Super::BeginPlay();

	Registry.AddUnique(this);
}

void AHookGuide::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 自分を外すついでに、無効になったエントリもここで掃除する
	Registry.RemoveAllSwap([this](const TWeakObjectPtr<AHookGuide>& Entry)
	{
		return !Entry.IsValid() || Entry.Get() == this;
	});

	Super::EndPlay(EndPlayReason);
}

const TArray<TWeakObjectPtr<AHookGuide>>& AHookGuide::GetAll()
{
	return Registry;
}

// Called every frame
void AHookGuide::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

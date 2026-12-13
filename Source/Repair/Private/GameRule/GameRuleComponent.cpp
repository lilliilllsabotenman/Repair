// Fill out your copyright notice in the Description page of Project Settings.


#include "GameRule/GameRuleComponent.h"
#include "Engine/Engine.h"
#include "Character/MyCharacter.h"
#include "EnhancedInputComponent.h"
#include "Tracking/GenericRayObjectGetterComponent.h"
#include "Stage/GoalObjectActor.h"

// Sets default values for this component's properties
UGameRuleComponent::UGameRuleComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UGameRuleComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AItemParent::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		AItemParent* MyActor = Cast<AItemParent>(Actor);
		if (MyActor != nullptr)
		{
			ItemObjects.Add(MyActor);
		}
	}

	TArray<AActor*> GoalTargetActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), GoalTargetClass, GoalTargetActors);
	GoalCount = GoalTargetActors.Num();

	if (AActor* Owner = GetOwner())
	{
		RayGetter = Owner->FindComponentByClass<UGenericRayObjectGetterComponent>();
	}


}
// Called every frame
void UGameRuleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	

	// ...
}

bool UGameRuleComponent::MissionCompleted()
{
	for (AItemParent* Actor : ItemObjects)
	{
		const bool bCompleted = Actor->IsCompleted();
		if (!bCompleted) return false;
	}
	return true;
}

void UGameRuleComponent::BindInput(UEnhancedInputComponent* EnhancedInput)
{
	if (!EnhancedInput) return;

    if (GoalAction)
    {
        EnhancedInput->BindAction(GoalAction, ETriggerEvent::Triggered, this, &UGameRuleComponent::Goal);
        EnhancedInput->BindAction(GoalAction, ETriggerEvent::Completed, this, &UGameRuleComponent::GoalRelease);
    }
}

void UGameRuleComponent::Goal()
{
	if (!RayGetter) return;

	AActor* HitActor = RayGetter->GetCachedHitActor();
	if (!HitActor) return;

	AGoalObjectActor* Goal = Cast<AGoalObjectActor>(HitActor);
	if (!Goal) return;

	if (Goal -> IsCompleted) return;

	Gauge += 0.01f;

	if (Gauge >= 1.0f)
	{
		// GoalはTriggered(押下中は毎フレーム)で呼ばれるため、OnGoalReachedより先に完了を立てて
		// 同じゴールで二度発火しないようにする(BP側で演出Widgetが毎フレーム生成されるのを防ぐ)
		Goal->IsCompleted = true;
		Gauge = 0;

		Goal->OnGoalReached();

		GoalCount--;

		if (GoalCount == 0)
		{
			Cast<AMyCharacter>(GetOwner())->Goal();
		}
	}
}

void UGameRuleComponent::GoalRelease()
{
	Gauge = 0;
}
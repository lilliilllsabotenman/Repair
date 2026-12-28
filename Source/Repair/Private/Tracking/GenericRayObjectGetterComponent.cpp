// Fill out your copyright notice in the Description page of Project Settings.
// GenericRayObjectGetterComponent.cpp

#include "Tracking/GenericRayObjectGetterComponent.h"
#include "Camera/CameraComponent.h"

UGenericRayObjectGetterComponent::UGenericRayObjectGetterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGenericRayObjectGetterComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* Owner = GetOwner())
	{
		Camera = Owner->FindComponentByClass<UCameraComponent>();
	}
}

void UGenericRayObjectGetterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!Camera) return;

	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * TraceDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());

	FHitResult Hit;
	CachedHitActor = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, TraceChannel, Params) ? Hit.GetActor() : nullptr;
}

bool UGenericRayObjectGetterComponent::IsLookingAtClass(TSubclassOf<AActor> ClassToCheck, AActor*& OutHitActor) const
{
	OutHitActor = CachedHitActor;

	if (!CachedHitActor || !ClassToCheck) return false;

	return CachedHitActor->IsA(ClassToCheck);
}

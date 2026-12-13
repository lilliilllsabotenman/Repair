// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Kismet/GameplayStatics.h"
#include "CoreMinimal.h"
#include "Item/ItemParent.h"
#include "Character/CharacterComponent.h"
#include "Components/ActorComponent.h"
#include "GameRuleComponent.generated.h"

class UInputAction;
class UEnhancedInputComponent;
class UGenericRayObjectGetterComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SPACEGAMEPROJECT_API UGameRuleComponent : public UActorComponent, public ICharacterComponent
{
	GENERATED_BODY()

protected:

	UPROPERTY()
	TArray<AItemParent*> ItemObjects;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Input")
	UInputAction* GoalAction = nullptr;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameRule")
	TSubclassOf<AActor> GoalTargetClass;

	int32 GoalCount = 0;

	// Owner側のGenericRayObjectGetterComponentを参照し、注視中アクターのクラスを取得するために使う
	UPROPERTY()
	UGenericRayObjectGetterComponent* RayGetter = nullptr;

public:
	// Sets default values for this component's properties
	UGameRuleComponent();

	virtual void BindInput(UEnhancedInputComponent* EnhancedInput) override;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool MissionCompleted();

	const TArray<AItemParent*>& GetItemObjects() const { return ItemObjects; }

	void Goal();
	void GoalRelease();


	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameRule")
	float Gauge = 0;
};
	
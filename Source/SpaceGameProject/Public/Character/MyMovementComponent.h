#pragma once

#include "CoreMinimal.h"
#include "GameRule/StateObserver.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/CharacterComponent.h"
#include "InputActionValue.h"
#include "Rotation/RotationEventHub.h"
#include "MyMovementComponent.generated.h"

class UCameraComponent;
class UEnhancedInputComponent;
class UInputAction;
class URopeSolverComponent;

UCLASS()
class SPACEGAMEPROJECT_API
UMyMovementComponent : public UCharacterMovementComponent, public ICharacterComponent
{
    GENERATED_BODY()

public:

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	UInputAction* MoveAction=nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	UInputAction* JumpAction=nullptr;
	
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	UInputAction* DashShiftAction=nullptr;


    UFUNCTION(BlueprintPure, Category = "Movement")
    FVector GetPlayerLocalVelocity() const;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float JumpForce = 600.f;

private :

    bool bIsDash = false;

    // ダッシュ残弾。着地でtrueに回復し、ダッシュ発動で消費(false)する
    bool bHasDashCharge = false;

    IStateObserver* StateObserver = nullptr;

    FVector CharacterDirection = FVector::DownVector;

    FRotator FixedRot = FRotator::ZeroRotator;

    UCameraComponent* Camera = nullptr;

    UPROPERTY()
    TScriptInterface<IRotationEventHub> RotationHub;

    UPROPERTY()
    URopeSolverComponent* RopeSolverComp = nullptr;

    void PlayerRotationSolver();

public:

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void BindInput(UEnhancedInputComponent* EnhancedInput) override;

    void SetRotation(FVector NewDirection);

    FVector GetCurrentGravity() const;

private:

    void Move(const FInputActionValue& Value);
    void RequestJump();
    void DashShift();
    void _DashShift();
};


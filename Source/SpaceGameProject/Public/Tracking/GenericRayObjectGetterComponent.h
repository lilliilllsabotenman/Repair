// Fill out your copyright notice in the Description page of Project Settings.
// GenericRayObjectGetterComponent.h

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "GenericRayObjectGetterComponent.generated.h"

class UCameraComponent;

// OwnerのCameraComponentから毎Tickラインをトレースし、注視先アクターを保持する汎用コンポーネント。
// IsLookingAtClassでBP側から任意クラスとの照合を行える
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SPACEGAMEPROJECT_API UGenericRayObjectGetterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGenericRayObjectGetterComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GenericRayObjectGetter")
	float TraceDistance = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GenericRayObjectGetter")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	// CachedHitActorが指定クラスにキャスト可能ならTrue。OutHitActorには照合結果に関わらずCachedHitActorを返す
	UFUNCTION(BlueprintCallable, Category = "GenericRayObjectGetter")
	bool IsLookingAtClass(TSubclassOf<AActor> ClassToCheck, AActor*& OutHitActor) const;

	AActor* GetCachedHitActor() const { return CachedHitActor; }

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	// Owner所有のCameraComponent(BeginPlayで解決)
	UPROPERTY()
	UCameraComponent* Camera = nullptr;

	UPROPERTY()
	AActor* CachedHitActor = nullptr;
};
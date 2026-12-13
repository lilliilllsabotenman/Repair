#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GravityController.generated.h"

// 重力方向に合わせて視点操作を補正するPlayerController
UCLASS()
class AGravityController : public APlayerController
{
	GENERATED_BODY()

public:

	// 重力基準の空間で視点入力を処理し、ControlRotationを更新する
	virtual void UpdateRotation(float DeltaTime) override;

	// ワールド基準の回転 → 重力を真下とみなした空間の回転
	UFUNCTION(BlueprintPure)
	static FRotator GetGravityRelativeRotation(FRotator Rotation, FVector GravityDirection);

	// 重力基準の回転 → ワールド基準の回転
	UFUNCTION(BlueprintPure)
	static FRotator GetGravityWorldRotation(FRotator Rotation, FVector GravityDirection);

	// 重力方向の変化をこの速さ(度/秒)で追従させる。カメラ基準の切り替えを滑らかにする。
	UPROPERTY(EditDefaultsOnly, Category = "Gravity")
	float GravityEaseSpeed = 180.f;

private:

	// UpdateRotationが実際に基準として使う、滑らかに追従した重力方向。
	FVector SmoothedGravityDirection = FVector::DownVector;
};
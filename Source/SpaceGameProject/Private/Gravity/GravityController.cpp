#include "Gravity/GravityController.h"
#include "GameFramework/Character.h"

void AGravityController::UpdateRotation(float DeltaTime)
{
	// キャラの足元方向を重力方向とする
	FVector GravityDirection = FVector::DownVector;

	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		GravityDirection = -PlayerCharacter->GetActorUpVector();
	}

	// 急な切り替えでカメラが飛ばないよう補間
	SmoothedGravityDirection = FMath::VInterpNormalRotationTo(
		SmoothedGravityDirection,
		GravityDirection,
		DeltaTime,
		GravityEaseSpeed);

	// 重力基準の回転に変換
	FRotator ViewRotation = GetControlRotation();


	ViewRotation =
		GetGravityRelativeRotation(
			ViewRotation,
			SmoothedGravityDirection);

	ViewRotation.Roll = 0;

	// 視点入力を適用(Pitch制限も重力基準でかかる)
	FRotator DeltaRot(RotationInput);

	if (PlayerCameraManager)
	{
		PlayerCameraManager->ProcessViewRotation(
			DeltaTime,
			ViewRotation,
			DeltaRot);

		ViewRotation.Roll = 0;

		// ワールド基準に戻して保存
		SetControlRotation(GetGravityWorldRotation(ViewRotation, SmoothedGravityDirection));
	}

	// Pawnの向きを合わせる
	APawn* const P = GetPawnOrSpectator();

	if (P)
	{
		P->FaceRotation(ViewRotation, DeltaTime);
	}
}

FRotator AGravityController::GetGravityRelativeRotation(
	FRotator Rotation,
	FVector GravityDirection)
{
	// 重力方向をDownVectorに合わせる回転を掛ける
	if (!GravityDirection.Equals(FVector::DownVector))
	{
		FQuat GravityRotation = FQuat::FindBetweenNormals(GravityDirection, FVector::DownVector);
		FRotator Result = (GravityRotation * Rotation.Quaternion()).Rotator(); 
		return Result;
	}

	return Rotation;
}

FRotator AGravityController::GetGravityWorldRotation(
	FRotator Rotation,
	FVector GravityDirection)
{


	// DownVectorを重力方向に戻す回転を掛ける(Relativeの逆変換)
	if (!GravityDirection.Equals(FVector::DownVector))
	{
		FQuat GravityRotation = FQuat::FindBetweenNormals(FVector::DownVector, GravityDirection);
		return (GravityRotation * Rotation.Quaternion()).Rotator();
	}
	return Rotation;
}
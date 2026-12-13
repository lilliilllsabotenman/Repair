// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HookGuide.generated.h"

UCLASS()
class SPACEGAMEPROJECT_API AHookGuide : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHookGuide();

	// SpawnActorの位置引数を反映させるためのルートコンポーネント
	UPROPERTY(VisibleAnywhere, Category = "HookGuide")
	TObjectPtr<USceneComponent> Root;

	// レベル上に存在するHookGuideの一覧。無効な弱参照が混ざり得るので呼び出し側でスキップすること。
	// HookGuideFinderはフック可否判定のため毎フレームこれを引くので、GetAllActorsOfClassは使わない
	static const TArray<TWeakObjectPtr<AHookGuide>>& GetAll();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	static TArray<TWeakObjectPtr<AHookGuide>> Registry;
};

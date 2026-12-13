// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TrackableComponent.generated.h"

class UTrackerKey;

// 追跡対象になりうることを示す目印コンポーネント。任意のアクターに付けられる。
// 登録時に自分をレジストリへ載せるので、追跡側はレベル上の全アクターを総なめせず
// Keyから直接対象を引ける(GenericObjectTrackerComponent / GuideDirectionComponent)。
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SPACEGAMEPROJECT_API UTrackableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trackable")
	UTrackerKey* Key = nullptr;

	// Keyが一致するTrackableComponentを持つアクターを返す。見つからなければnullptr。
	// 同じKeyが複数あった場合はどれが返るか不定(Keyは1対1で使う前提)
	static AActor* FindActorByKey(const UWorld* World, const UTrackerKey* InKey);

protected:
	virtual void OnRegister() override;
	virtual void OnUnregister() override;

private:
	// ゲームワールドに存在する全インスタンス。破棄済みを掴まないよう弱参照で持つ
	static TArray<TWeakObjectPtr<UTrackableComponent>> Registry;
};

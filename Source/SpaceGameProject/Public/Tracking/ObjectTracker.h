// Fill out your copyright notice in the Description page of Project Settings.
// ObjectTracker.h

#pragma once

#include "CoreMinimal.h"
#include "ObjectTracker.generated.h"

class UUserWidget;

// 距離に応じたスケーリングの設定。距離スケーリングが欲しい追跡対象だけがオプトインで使う
USTRUCT(BlueprintType)
struct FDistanceScaleSettings
{
	GENERATED_BODY()

	// この距離以下ではマーカーを最大サイズにする
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ObjectTracker")
	float MinDistance = 500.0f;

	// この距離以上ではマーカーを最小サイズにする
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ObjectTracker")
	float MaxDistance = 5000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ObjectTracker")
	float MinScale = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ObjectTracker")
	float MaxScale = 1.5f;
};

// マーカークラス1種類ぶんの遊休Widget置き場。
// TMapの値にTArrayを直接持たせられない(ネストコンテナ非対応)ため、構造体で包んで持つ。
USTRUCT()
struct FMarkerWidgetPool
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<UUserWidget*> Idle;
};

// 追跡対象ごとのマーカーWidget・スクリーン座標を保持する汎用の描画マネージャー。
// Characterが1個所有し、ItemTrackerComponentなど複数のコンポーネントに配って使い回す想定。
// キーはUObject*なので、追跡対象がAActorである必要はない(座標は呼び出し側が渡す)。
//
// マーカーWidgetは解除時に破棄せずプールへ戻し、再登録時に使い回す。CreateWidgetは
// NewObject+WidgetTree複製+RebuildWidget+Slate構築を伴って高価なので、表示/非表示のたびに
// 作り直すと、登録と解除を毎フレーム往復する呼び出し元(ScanComponent等)で破綻するため。
UCLASS()
class SPACEGAMEPROJECT_API UObjectTracker : public UObject
{
	GENERATED_BODY()

public:
	// Keyに対応するマーカーWidgetを用意する。既に登録済みなら何もしない
	// UObjectTrackerは素のUObjectでGetWorld()のOuterチェーン解決に頼れないため、Worldは呼び出し側から渡す
	void RegisterTarget(UObject* Key, TSubclassOf<UUserWidget> MarkerWidgetClass, UWorld* World);

	// Keyの登録を解除する。マーカーWidgetは破棄せずCollapsedにしてプールへ戻す
	void UnregisterTarget(UObject* Key);

	// WorldLocationをスクリーンに投影してマーカー位置・表示/非表示を更新する
	void UpdatePosition(UObject* Key, const FVector& WorldLocation, UWorld* World);

	// 距離に応じてマーカーの大きさを変える。距離スケーリングが不要な追跡対象は呼ばなくてよい
	void ApplyDistanceScale(UObject* Key, const FVector& WorldLocation, const FDistanceScaleSettings& ScaleSettings, UWorld* World);

	// 常時1個の案内用。画面内ならそのまま追従し、画面外/背後なら画面端(EdgeMargin分内側)にクランプしつつ
	// ターゲット方向へ矢印(Widgetのレンダー角度)を回転させる。矢印画像の「正面=上」を前提にした角度計算
	void UpdateDirectionalPosition(UObject* Key, const FVector& WorldLocation, UWorld* World, float EdgeMargin = 64.0f);

	// Keyのマーカーが名前"Appear"のWidget Animationを持っていれば無限ループ再生する。無ければ何もしない
	void PlayAppearAnimation(UObject* Key);

	// 現役・プール双方のマーカーをビューポートから外して手放す。レベルを畳む時などに使う
	void ReleaseAll();

private:
	UPROPERTY()
	TMap<UObject*, UUserWidget*> MarkerWidgets;

	UPROPERTY()
	TMap<UObject*, FVector2D> ScreenPositions;

	// 解除済みマーカーの再利用置き場。マーカークラスごとに分ける
	UPROPERTY()
	TMap<TSubclassOf<UUserWidget>, FMarkerWidgetPool> IdlePools;

	// 1クラスあたりの遊休保持上限。これを超えた分は素直に破棄する
	static constexpr int32 MaxIdlePerClass = 64;

	// プールから1個取り出す。空なら新規生成してビューポートへ載せる
	UUserWidget* AcquireMarker(TSubclassOf<UUserWidget> MarkerWidgetClass, UWorld* World);

	// 使い回す個体に前回の拡大率・回転・アニメーションが残らないよう初期状態へ戻す
	static void ResetMarkerVisualState(UUserWidget* Marker);
};

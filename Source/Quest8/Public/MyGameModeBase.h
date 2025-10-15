#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

UCLASS()
class QUEST8_API AMyGameModeBase : public AGameModeBase
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category = "Wave")
    TSubclassOf<class AEnemyBase> EnemyClass;

    UPROPERTY(EditDefaultsOnly, Category = "Wave")
    float TimeBetweenWaves;

    TArray<AActor*> SpawnPoints;

    UPROPERTY(EditDefaultsOnly, Category = "Wave")
    int32 BaseNumEnemies;

    int32 WaveCount;

    void StartWave();
    void SpawnEnemies();

    int32 CurrentWave;
    int32 EnemiesRemaining;

public:
    void OnEnemyDied(class AEnemyBase* KilledEnemy);
};
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameStateBase.generated.h"

UCLASS()
class QUEST8_API AMyGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
protected:
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Wave")
    int32 CurrentWave;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Wave")
    int32 EnemiesRemaining;

public:
    void SetCurrentWave(int32 NewWave);

    void SetEnemiesRemaining(int32 NewCount);

    UFUNCTION(BlueprintPure, Category = "Wave")
    int32 GetEnemiesRemaining() const { return EnemiesRemaining; }

    UFUNCTION(BlueprintPure, Category = "Wave")
    int32 GetCurrentWave() const { return CurrentWave; }
};

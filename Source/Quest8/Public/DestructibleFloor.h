#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleFloor.generated.h"

UCLASS()
class QUEST8_API ADestructibleFloor : public AActor
{
    GENERATED_BODY()

public:
    ADestructibleFloor();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* FloorMesh;

    UPROPERTY(EditDefaultsOnly, Category = "Config")
    float RespawnTime;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
    float Health;

    float MaxHealth;

    bool bIsDestroyed;

    FTimerHandle RespawnTimerHandle;

    void HideAndBeginRespawn();
    void RespawnFloor();

public:
    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
};
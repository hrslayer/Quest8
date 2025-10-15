#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

UENUM(BlueprintType)
enum class EAIState : uint8
{
    EAS_Idle,      // 대기
    EAS_Chasing,   // 추격
    EAS_Attacking  // 공격
};

UCLASS()
class QUEST8_API AEnemyBase : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyBase();

    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

protected:
    virtual void BeginPlay() override;

    EAIState CurrentState;

    UPROPERTY()
    class AAIController* AIController;

    UPROPERTY()
    class AMyCharacter* TargetPlayer;

    UPROPERTY(EditAnywhere, Category = "AI")
    float AttackDistance;

    UPROPERTY(EditAnywhere, Category = "AI")
    float AttackDamage;

    UPROPERTY(EditAnywhere, Category = "AI")
    float AttackCooldown; 

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
    float CurrentHealth;

    FTimerHandle AttackTimerHandle;

    void ChasePlayer();
    void AttackPlayer();
    void ResetAttack(); 

    void SetAIState(EAIState NewState);

public:
    virtual void Tick(float DeltaTime) override;
};
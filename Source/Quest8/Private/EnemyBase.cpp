#include "EnemyBase.h"
#include "AIController.h"            
#include "MyCharacter.h"        
#include "Kismet/GameplayStatics.h"    
#include "TimerManager.h"           
#include "MyGameModeBase.h"

AEnemyBase::AEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    AttackDistance = 250.0f;
    AttackDamage = 10.0f;
    AttackCooldown = 2.0f;
    MaxHealth = 100.0f;
    CurrentHealth = MaxHealth;
}

void AEnemyBase::BeginPlay()
{
    Super::BeginPlay();


    AIController = Cast<AAIController>(GetController());
    TargetPlayer = Cast<AMyCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

    SetAIState(EAIState::EAS_Chasing);
}

void AEnemyBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!TargetPlayer) return;

    switch (CurrentState)
    {
    case EAIState::EAS_Chasing:
        ChasePlayer();
        break;
    case EAIState::EAS_Attacking:
        break;
    }
}

void AEnemyBase::ChasePlayer()
{
    float DistanceToPlayer = GetDistanceTo(TargetPlayer);

    if (DistanceToPlayer <= AttackDistance)
    {
        AttackPlayer();
    }
    else
    {
        if (AIController)
        {
            AIController->MoveToActor(TargetPlayer, 50.0f);
        }
    }
}

void AEnemyBase::AttackPlayer()
{
    SetAIState(EAIState::EAS_Attacking);

    if (AIController)
    {
        AIController->StopMovement();
    }

    UE_LOG(LogTemp, Warning, TEXT("Enemy Attacks!"));

    UGameplayStatics::ApplyDamage(TargetPlayer, AttackDamage, AIController, this, UDamageType::StaticClass());

    GetWorldTimerManager().SetTimer(AttackTimerHandle, this, &AEnemyBase::ResetAttack, AttackCooldown, false);
}

void AEnemyBase::ResetAttack()
{
    SetAIState(EAIState::EAS_Chasing);
}

void AEnemyBase::SetAIState(EAIState NewState)
{
    CurrentState = NewState;
}

float AEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    if (ActualDamage > 0.0f)
    {
        CurrentHealth -= ActualDamage;
        UE_LOG(LogTemp, Warning, TEXT("Enemy took %f damage. Current health: %f"), ActualDamage, CurrentHealth);

        if (CurrentHealth <= 0.0f)
        {
            UE_LOG(LogTemp, Warning, TEXT("Enemy has died."));
            AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(GetWorld());
            if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(GameModeBase))
            {
                MyGameMode->OnEnemyDied(this);
            }
            Destroy();
        }
    }

    return ActualDamage;
}

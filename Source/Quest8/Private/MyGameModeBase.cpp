#include "MyGameModeBase.h"
#include "MyGameStateBase.h"
#include "EnemyBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Actor.h"


void AMyGameModeBase::BeginPlay()
{
    Super::BeginPlay();

    UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("SpawnPoint"), SpawnPoints);

    WaveCount = 0;
    BaseNumEnemies = 3; // 첫 웨이브는 3마리
    CurrentWave = 0;
    EnemiesRemaining = 0;
    TimeBetweenWaves = 5.0f;

    StartWave(); // 첫 웨이브 시작
}

void AMyGameModeBase::StartWave()
{
    WaveCount++;
    int32 NumEnemiesToSpawn = BaseNumEnemies + (WaveCount - 1) * 2; // 웨이브마다 2마리씩 증가

    // GameState에 현재 웨이브 정보와 스폰할 적 수 업데이트
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (GS)
    {
        GS->SetCurrentWave(WaveCount);
        GS->SetEnemiesRemaining(NumEnemiesToSpawn);
    }

    UE_LOG(LogTemp, Warning, TEXT("Wave %d Started! Spawning %d enemies."), WaveCount, NumEnemiesToSpawn);

    for (int32 i = 0; i < NumEnemiesToSpawn; ++i)
    {
        if (SpawnPoints.Num() > 0)
        {
            int32 RandomIndex = FMath::RandRange(0, SpawnPoints.Num() - 1);
            FVector SpawnLocation = SpawnPoints[RandomIndex]->GetActorLocation();
            FRotator SpawnRotation = SpawnPoints[RandomIndex]->GetActorRotation();

            GetWorld()->SpawnActor<AEnemyBase>(EnemyClass, SpawnLocation, SpawnRotation);
        }
    }
}

void AMyGameModeBase::SpawnEnemies()
{
    int32 NumEnemiesToSpawn = 2 + (CurrentWave * 2);
    EnemiesRemaining = NumEnemiesToSpawn;

    for (int32 i = 0; i < NumEnemiesToSpawn; ++i)
    {
        FVector SpawnLocation = FVector(FMath::FRandRange(-500.f, 500.f), FMath::FRandRange(-500.f, 500.f), 100.f);
        FRotator SpawnRotation = FRotator::ZeroRotator;

        GetWorld()->SpawnActor<AEnemyBase>(EnemyClass, SpawnLocation, SpawnRotation);
    }
}

void AMyGameModeBase::OnEnemyDied(AEnemyBase* KilledEnemy)
{
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (GS)
    {
        int32 Remaining = GS->GetEnemiesRemaining() - 1;
        GS->SetEnemiesRemaining(Remaining);

        if (Remaining <= 0)
        {
            UE_LOG(LogTemp, Warning, TEXT("Wave %d Cleared!"), GS->GetCurrentWave());
            FTimerHandle TimerHandle_NextWave;
            GetWorldTimerManager().SetTimer(TimerHandle_NextWave, this, &AMyGameModeBase::StartWave, TimeBetweenWaves, false);
        }
    }
}
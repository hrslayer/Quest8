#include "MyGameStateBase.h"
#include "Net/UnrealNetwork.h"

void AMyGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AMyGameStateBase, CurrentWave);
    DOREPLIFETIME(AMyGameStateBase, EnemiesRemaining);
}

void AMyGameStateBase::SetCurrentWave(int32 NewWave)
{
    if (HasAuthority())
    {
        CurrentWave = NewWave;
    }
}

void AMyGameStateBase::SetEnemiesRemaining(int32 NewCount)
{
    if (HasAuthority())
    {
        EnemiesRemaining = NewCount;
    }
}
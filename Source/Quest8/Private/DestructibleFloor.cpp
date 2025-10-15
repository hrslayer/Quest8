#include "DestructibleFloor.h"
#include "TimerManager.h"

ADestructibleFloor::ADestructibleFloor()
{
    PrimaryActorTick.bCanEverTick = false;
    FloorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorMesh"));
    RootComponent = FloorMesh;
    Health = 30.0f;

    RespawnTime = 10.0f;
    bIsDestroyed = false;
}

void ADestructibleFloor::BeginPlay()
{
    Super::BeginPlay();

    MaxHealth = Health;
}

float ADestructibleFloor::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (bIsDestroyed)
    {
        return 0.0f;
    }

    const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    Health -= ActualDamage;

    UE_LOG(LogTemp, Warning, TEXT("Floor Damaged, Health: %f"), Health);

    if (Health <= 0.0f)
    {
        HideAndBeginRespawn();
    }
    return ActualDamage;
}

void ADestructibleFloor::HideAndBeginRespawn()
{
    bIsDestroyed = true;
    UE_LOG(LogTemp, Warning, TEXT("Floor Destroyed! Respawning in %f seconds."), RespawnTime);

    FloorMesh->SetVisibility(false);

    FloorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &ADestructibleFloor::RespawnFloor, RespawnTime, false);
}

void ADestructibleFloor::RespawnFloor()
{
    bIsDestroyed = false;
    UE_LOG(LogTemp, Warning, TEXT("Floor Respawned!"));

    Health = MaxHealth;

    FloorMesh->SetVisibility(true);

    FloorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}
#include "MyCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"
#include "EnhancedInputComponent.h"            
#include "EnhancedInputSubsystems.h"        
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"

AMyCharacter::AMyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // 기본 스탯 설정
    MaxHealth = 100.0f;
    Health = MaxHealth;
    AttackPower = 30.0f;
    MaxAmmo = 6;
    CurrentAmmo = MaxAmmo;
    PelletsPerShot = 8;     
    SpreadAngle = 10.0f;   
    bIsReloading = false;
    TimeBetweenShots = 0.5f;     
    TimePerShellReload = 0.5f;   
    bCanFire = true;
    bIsReloading = false;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(RootComponent);
}

void AMyCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    CurrentAmmo = MaxAmmo;
    OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);

    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

void AMyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AMyCharacter::Fire);
        EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AMyCharacter::StartReload);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
    }
}

void AMyCharacter::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller)
    {
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}


void AMyCharacter::Fire()
{
    // 펌프 액션 딜레이 중에는 발사 불가
    if (!bCanFire)
    {
        return;
    }

    // 장전 중에 발사를 시도하면, 장전 중지
    if (bIsReloading)
    {
        StopReload();
    }

    // 탄약이 없으면 발사 불가
    if (CurrentAmmo <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("No Ammo!"));
        return;
    }

    CurrentAmmo--;
    UE_LOG(LogTemp, Warning, TEXT("Shot Fired. Ammo left: %d"), CurrentAmmo);
    OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);

    bCanFire = false;

    if (FireMontage)
    {
        UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
        if (AnimInstance)
        {
            AnimInstance->Montage_Play(FireMontage, 1.0f);
        }
    }

    FVector Location;
    FRotator Rotation;
    GetController()->GetPlayerViewPoint(Location, Rotation);

    for (int32 i = 0; i < PelletsPerShot; ++i)
    {
        FRotator SpreadRotation = Rotation;
        float SpreadX = FMath::FRandRange(-SpreadAngle, SpreadAngle);
        float SpreadY = FMath::FRandRange(-SpreadAngle, SpreadAngle);
        SpreadRotation.Yaw += SpreadX;
        SpreadRotation.Pitch += SpreadY;

        FVector Start = Location;
        FVector End = Start + (SpreadRotation.Vector() * 5000);

        FHitResult HitResult;
        FCollisionQueryParams Params;
        Params.AddIgnoredActor(this);

        bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params);

        if (bHit && HitResult.GetActor())
        {
            if (ImpactParticle)
            {
                UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactParticle, HitResult.Location, HitResult.ImpactNormal.Rotation());
            }
            AActor* HitActor = HitResult.GetActor();
            FPointDamageEvent DamageEvent(AttackPower, HitResult, SpreadRotation.Vector(), nullptr);
            HitActor->TakeDamage(AttackPower, DamageEvent, GetController(), this);
        }
    }

    GetWorldTimerManager().SetTimer(PumpActionTimerHandle, this, &AMyCharacter::EnableFire, TimeBetweenShots, false);
}

void AMyCharacter::EnableFire()
{
    bCanFire = true;
}
void AMyCharacter::StartReload()
{
    if (bIsReloading || CurrentAmmo == MaxAmmo || !bCanFire)
    {
        return;
    }

    bIsReloading = true;
    UE_LOG(LogTemp, Warning, TEXT("Start Reloading..."));
    OnReloadStarted.Broadcast(CurrentAmmo,TimePerShellReload);

    GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AMyCharacter::ReloadOneShell, TimePerShellReload, true, TimePerShellReload);
}

void AMyCharacter::ReloadOneShell()
{
    CurrentAmmo++;
    UE_LOG(LogTemp, Warning, TEXT("Shell loaded. Current Ammo: %d"), CurrentAmmo);
    OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);

    OnReloadStarted.Broadcast(CurrentAmmo, TimePerShellReload);
    if (CurrentAmmo >= MaxAmmo)
    {
        StopReload();
    }
}

void AMyCharacter::StopReload()
{
    if (!bIsReloading) return;

    GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
    bIsReloading = false;
    UE_LOG(LogTemp, Warning, TEXT("Reload Stopped."));
    OnReloadStoped.Broadcast(CurrentAmmo);
}

void AMyCharacter::UpgradeAttackPower(float Amount)
{
    AttackPower += Amount;
}

float AMyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    Health = FMath::Clamp(Health - ActualDamage, 0.0f, MaxHealth);

    if (Health <= 0.0f)
    {
        UE_LOG(LogTemp, Warning, TEXT("Player Died"));
        OnPlayerDied.Broadcast();
    }
    return ActualDamage;
}
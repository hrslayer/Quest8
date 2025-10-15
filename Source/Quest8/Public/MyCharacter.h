#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "MyCharacter.generated.h"

class UInputMappingContext;
class UInputAction;

//이벤트 디스패처 선언
// 탄약 개수가 변경되었을때 (현재 탄약, 최대 탄약)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAmmoChanged, int32, CurrentAmmo, int32, MaxAmmo);
// 장전을 시작할때 (현재탄약, 장전시간)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReloadStarted,int32, CurrentAmmo, float, TimePerShell);
// 장전을 중지했을때 (현재 탄약)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReloadStoped, int32, CurrentAmmo);
// 플레이어 사망
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDied);

UCLASS()
class QUEST8_API AMyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMyCharacter();

protected:
    virtual void BeginPlay() override;
    
    //인풋
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* FireAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* ReloadAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* JumpAction;

    //에셋
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
    class UParticleSystem* ImpactParticle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    class UAnimMontage* FireMontage;

    //이벤트 디스패처
    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnAmmoChanged OnAmmoChanged;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnReloadStarted OnReloadStarted;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnReloadStoped OnReloadStoped;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnPlayerDied OnPlayerDied;

    //플레이어 변수
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
    float Health;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
    float AttackPower;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    int32 CurrentAmmo;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    float TimeBetweenShots;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    float TimePerShellReload;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    int32 MaxAmmo;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    int32 PelletsPerShot;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    float SpreadAngle;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Combat|Shotgun")
    bool bIsReloading;


    bool bCanFire;


    FTimerHandle PumpActionTimerHandle; 
    FTimerHandle ReloadTimerHandle;    


    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Fire();
    void StartReload();
    void StopReload();          
    void ReloadOneShell();      
    void EnableFire();           

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void UpgradeAttackPower(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Stats")
    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

private:

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class UCameraComponent* Camera;
};
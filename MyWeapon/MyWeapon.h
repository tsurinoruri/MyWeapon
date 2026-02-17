#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyWeapon.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
    Melee   UMETA(DisplayName = "Melee"),
    Ranged  UMETA(DisplayName = "Range")
};

UCLASS(Blueprintable, BlueprintType)
class PIVOGEDDON_API AWeapon : public AActor
{
    GENERATED_BODY()

public:
    AWeapon();

protected:
    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USceneComponent* Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComponent;

    // Characteristics
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    int32 WeaponDamage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    int32 MaxPatrons;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    int32 CurrentPatrons;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    FString AmmunitionType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    FString WeaponName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Stats")
    EWeaponType WeaponType;

public:
    // Getters
    UFUNCTION(BlueprintPure, Category = "Weapon")
    FString GetWeaponName() const { return WeaponName; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetWeaponDamage() const { return WeaponDamage; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetMaxPatrons() const { return MaxPatrons; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentPatrons() const { return CurrentPatrons; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    FString GetAmmoType() const { return AmmunitionType; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    EWeaponType GetWeaponTypeEnum() const { return WeaponType; }

    // Functions
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void AddAmmo(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Attack();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    FString GetInfo() const;

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void DisplayInfo() const;

protected:
    virtual void BeginPlay() override;
    void ValidateParams();
    bool PerformLineTrace(FHitResult& OutHit);
};
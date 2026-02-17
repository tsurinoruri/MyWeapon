#include "MyWeapon.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"

AWeapon::AWeapon()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(Root);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Inicialization
    WeaponDamage = 10;
    MaxPatrons = 0;
    CurrentPatrons = 0;
    AmmunitionType = TEXT("none");
    WeaponName = TEXT("Default Weapon");
    WeaponType = EWeaponType::Melee;
}

void AWeapon::BeginPlay()
{
    Super::BeginPlay();
    ValidateParams();
}

void AWeapon::ValidateParams()
{
    if (WeaponDamage < 0) WeaponDamage = 0;
    if (MaxPatrons < 0) MaxPatrons = 0;
    if (CurrentPatrons < 0) CurrentPatrons = 0;
    if (CurrentPatrons > MaxPatrons) CurrentPatrons = MaxPatrons;
}

void AWeapon::AddAmmo(int32 Amount)
{
    if (WeaponType == EWeaponType::Ranged)
    {
        CurrentPatrons = FMath::Min(CurrentPatrons + Amount, MaxPatrons);
        UE_LOG(LogTemp, Log, TEXT("Added %d patrons. Current: %d/%d"),
            Amount, CurrentPatrons, MaxPatrons);
    }
}

void AWeapon::Attack()
{
    if (WeaponType == EWeaponType::Ranged)
    {
        if (CurrentPatrons <= 0)
        {
            UE_LOG(LogTemp, Warning, TEXT("%s: Not patrons!"), *WeaponName);
            return;
        }

        CurrentPatrons--;

        FHitResult Hit;
    }
    else // Melee
    {
        FHitResult Hit;

    }
}

FString AWeapon::GetInfo() const
{
    FString Info = FString::Printf(TEXT("=== %s ===\n"), *WeaponName);
    Info += FString::Printf(TEXT("Type: %s\n"),
        (WeaponType == EWeaponType::Melee ? TEXT("Melee") : TEXT("Range")));
    Info += FString::Printf(TEXT("Damage: %d\n"), WeaponDamage);

    if (WeaponType == EWeaponType::Ranged)
    {
        Info += FString::Printf(TEXT("Patrons: %d/%d\n"), CurrentPatrons, MaxPatrons);
        Info += FString::Printf(TEXT("Ammunition type: %s\n"), *AmmunitionType);
    }
    else
    {
        Info += TEXT("(Ammunitions not requires)\n");
    }

    return Info;
}

void AWeapon::DisplayInfo() const
{
    UE_LOG(LogTemp, Log, TEXT("%s"), *GetInfo());
}


bool AWeapon::PerformLineTrace(FHitResult& OutHit)
{
    if (!GetWorld() || !GetOwner())
    {
        return false;
    }

    FVector StartLocation;
    FVector EndLocation;

    AController* Controller = nullptr;
    AActor* OwnerActor = GetOwner();

    if (OwnerActor)
    {
        if (APawn* Pawn = Cast<APawn>(OwnerActor))
        {
            Controller = Pawn->GetController();
        }
    }

    if (Controller)
    {
        FVector CameraLocation;
        FRotator CameraRotation;
        Controller->GetPlayerViewPoint(CameraLocation, CameraRotation);

        StartLocation = CameraLocation;
    }
    else
    {
        StartLocation = GetActorLocation();
    }

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);
    QueryParams.AddIgnoredActor(GetOwner());
    QueryParams.bTraceComplex = true;

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        OutHit,
        StartLocation,
        EndLocation,
        ECC_Visibility,
        QueryParams
    );

#if WITH_EDITOR
    DrawDebugLine(
        GetWorld(),
        StartLocation,
        EndLocation,
        bHit ? FColor::Red : FColor::Green,
        false,
        2.0f,
        0,
        2.0f
    );

    if (bHit)
    {
        DrawDebugPoint(GetWorld(), OutHit.Location, 10.0f, FColor::Red, false, 2.0f);
    }
#endif

    return bHit;
}
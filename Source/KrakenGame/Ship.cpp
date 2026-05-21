#include "Ship.h"
#include "Components/StaticMeshComponent.h"

AShip::AShip()
{
    PrimaryActorTick.bCanEverTick = true;

    ShipMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ShipMesh"));
    RootComponent = ShipMesh;
    ShipMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    ShipMesh->SetIsReplicated(true);

    MovementSpeed = 100.0f;
    TargetLocation = FVector::ZeroVector;
    TargetRotation = FRotator::ZeroRotator;
    NextSpawnIndex = 0;

    bReplicates = true;
    AActor::SetReplicateMovement(true);
}

void AShip::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority())
    {
        TargetLocation = GetActorLocation();
        TargetRotation = GetActorRotation();
    }
}

void AShip::Tick(const float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (HasAuthority())
    {
        MoveShip(DeltaTime);
    }
}

void AShip::MoveShip(const float DeltaTime)
{
    const FVector CurrentLocation = GetActorLocation();
    const FRotator CurrentRotation = GetActorRotation();

    const FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, MovementSpeed);
    const FRotator NewRotation = FMath::RInterpConstantTo(CurrentRotation, TargetRotation, DeltaTime, MovementSpeed);

    SetActorLocationAndRotation(NewLocation, NewRotation, true);
}

FTransform AShip::GetNextSpawnPoint()
{
    const int32 Count = SpawnPointOffsets.Num();
    if (Count == 0)
    {
        return GetActorTransform();
    }

    const FVector LocalOffset = SpawnPointOffsets[NextSpawnIndex % Count];
    NextSpawnIndex++;

    const FVector WorldLocation = GetActorLocation() + GetActorRotation().RotateVector(LocalOffset);
    return FTransform(GetActorRotation(), WorldLocation);
}

void AShip::SetTargetLocation(const FVector& NewTarget)
{
    if (HasAuthority())
    {
        TargetLocation = NewTarget;
    }
}

void AShip::SetTargetRotation(const FRotator& NewTarget)
{
    if (HasAuthority())
    {
        TargetRotation = NewTarget;
    }
}

void AShip::SetMovementSpeed(const float NewSpeed)
{
    if (HasAuthority())
    {
        MovementSpeed = NewSpeed;
    }
}

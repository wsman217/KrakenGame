#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ship.generated.h"

UCLASS()
class KRAKENGAME_API AShip : public AActor
{
    GENERATED_BODY()

public:
    AShip();

    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Ship Movement")
    void SetTargetLocation(const FVector& NewTarget);

    UFUNCTION(BlueprintCallable, Category = "Ship Movement")
    void SetTargetRotation(const FRotator& NewTarget);

    UFUNCTION(BlueprintCallable, Category = "Ship Movement")
    void SetMovementSpeed(float NewSpeed);

    UFUNCTION(BlueprintCallable, Category = "Spawning")
    FTransform GetNextSpawnPoint();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TArray<FVector> SpawnPointOffsets;

    UPROPERTY()
    FVector TargetLocation;

    UPROPERTY()
    FRotator TargetRotation;

    UPROPERTY(EditDefaultsOnly, Category = "Ship Movement")
    float MovementSpeed;

    UPROPERTY(VisibleAnywhere)
    USkeletalMeshComponent* ShipMesh;

private:
    void MoveShip(float DeltaTime);

    int32 NextSpawnIndex;
};

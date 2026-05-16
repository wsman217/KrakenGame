#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "KrakenCharacter.generated.h"

UCLASS()
class KRAKENGAME_API AKrakenCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AKrakenCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
    void MoveForward(float Value);
    void MoveRight(float Value);

private:
    UPROPERTY(VisibleAnywhere)
    class UCameraComponent* FirstPersonCameraComponent;

    UPROPERTY(VisibleAnywhere)
    USkeletalMeshComponent* FirstPersonMesh;
};

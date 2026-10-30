
#include "PAC1AnimInstance.h"

#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UPAC1AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    APawn* Pawn = TryGetPawnOwner();

    if (!Pawn)
    {
        return;
    }

    // Velocitat horitzontal del personatge
    const FVector Velocity = Pawn->GetVelocity();
    GroundSpeed = FVector(Velocity.X, Velocity.Y, 0.0f).Size();

    // Comprovem si el personatge es mou
    bShouldMove = GroundSpeed > 3.0f;

    // Comprovem si salta o cau
    if (ACharacter* Character = Cast<ACharacter>(Pawn))
    {
        bIsFalling =
            Character->GetCharacterMovement()->IsFalling();
    }
}

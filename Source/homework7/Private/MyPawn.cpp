#include "MyPawn.h"
#include "MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

AMyPawn::AMyPawn()
{

	PrimaryActorTick.bCanEverTick = true;

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	SetRootComponent(StaticMeshComp);
	StaticMeshComp->SetSimulatePhysics(false);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(StaticMeshComp);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = false;

	SpringArmComp->bInheritPitch = true;
	SpringArmComp->bInheritYaw = true;
	SpringArmComp->bInheritRoll = false;


	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp,USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;


}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	

}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetController()))
		{
			if (PlayerController->MoveAcion)
			{
				EnhancedInput->BindAction(
					PlayerController->MoveAcion,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Move
				);
			}

			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Look
				);
			}
		}
	}

}


void AMyPawn::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (!Controller) return;
	{
		
		if (FMath::Abs(MovementVector.X) > 0.0f)
		{
			//FVector ForwardDirection = GetActorForwardVector();
			//AddActorLocalOffset(ForwardDirection * MovementVector.X * MoveSpeed * GetWorld()->GetDeltaSeconds());
			AddActorLocalOffset(FVector(MovementVector.X * MoveSpeed * GetWorld()->GetDeltaSeconds(), 0, 0));
		}

		
		if (FMath::Abs(MovementVector.Y) > 0.0f)
		{
			
			AddActorLocalOffset(FVector(0, MovementVector.Y * MoveSpeed * GetWorld()->GetDeltaSeconds(), 0));
		}
	}
}


void AMyPawn::Look(const FInputActionValue& Value)
{

	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{

		if (FMath::Abs(LookAxisVector.X) > 0.0f)
		{
			float YawDelta = LookAxisVector.X * MouseSensitivity;
			AddActorLocalRotation(FRotator(0.0f, YawDelta, 0.0f));
		}


		if (FMath::Abs(LookAxisVector.Y) > 0.0f && SpringArmComp)
		{
			FRotator CurrentRotation = SpringArmComp->GetRelativeRotation();

			float PitchDelta = -LookAxisVector.Y * MouseSensitivity;
			float NewPitch = FMath::Clamp(CurrentRotation.Pitch + PitchDelta, -80.0f, 80.0f);

			SpringArmComp->SetRelativeRotation(FRotator(NewPitch, CurrentRotation.Yaw, CurrentRotation.Roll));
		}
	}
}

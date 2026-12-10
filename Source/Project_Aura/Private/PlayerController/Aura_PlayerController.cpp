// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "PlayerController/Aura_PlayerController.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Aura_GameplayTags.h"
#include "EnhancedInputSubsystems.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "AbilitySystem/Aura_AbilitySystemComponent.h"
#include "Components/SplineComponent.h"
#include "GameFramework/Character.h"
#include "Input/Aura_InputComponent.h"
#include "Interaction/Enemy_HighlightInterface.h"
#include "UI/WidgetComponent/Aura_DamageTextComponent.h"

AAura_PlayerController::AAura_PlayerController()
{
	bReplicates = true;
	Spline = CreateDefaultSubobject<USplineComponent>("Spline");
}

void AAura_PlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
	AutoRun();
}

void AAura_PlayerController::ShowDamageNumber_Implementation(float DamageAmount, ACharacter* TargetCharacter, bool bBlockedHit, bool bCriticalHit)
{
	if (IsValid(TargetCharacter) && DamageTextComponentClass && IsLocalController())
	{
		UAura_DamageTextComponent* DamageText = NewObject<UAura_DamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent();
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(),FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		DamageText->SetDamageText(DamageAmount, bBlockedHit, bCriticalHit);
	}
}

void AAura_PlayerController::AutoRun()
{
	if (!bAutoRunning) return;
	if (APawn* ControlledPawn = GetPawn())
	{
		const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
		const FVector Direction = Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
		ControlledPawn->AddMovementInput(Direction);
		
		const float DistanceToDestination = (LocationOnSpline - CachedDestination).Length();
		if (DistanceToDestination <= AutoRunAcceptanceRadius)
		{
			bAutoRunning = false;
		}
	}
}

void AAura_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	checkf(AuraMappingContext,TEXT("AuraMappingContext is not set in the details panel"));
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()); IsValid(Subsystem))
	{
		Subsystem->AddMappingContext(AuraMappingContext,0);
	}
	
	/*Top-Down Properties*/
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	
	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode(InputModeData);
}

void AAura_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UAura_InputComponent* AuraInputComponent = CastChecked<UAura_InputComponent>(InputComponent);
	
	AuraInputComponent->BindAction(AuraMoveAction, ETriggerEvent::Triggered, this, &ThisClass::AuraMove);
	AuraInputComponent->BindAction(AuraShiftAction, ETriggerEvent::Started, this, &ThisClass::ShiftPressed);
	AuraInputComponent->BindAction(AuraShiftAction, ETriggerEvent::Completed, this, &ThisClass::ShiftReleased);
	AuraInputComponent->BindAbilityActions(InputConfigDataAsset, this, &ThisClass::AbilityInputTagPressed, &ThisClass::AbilityInputTagReleased, &ThisClass::AbilityInputTagHeld);
}

void AAura_PlayerController::AuraMove(const FInputActionValue& InputActionValue)
{
	if (GetAuraAsc() && GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_InputPressed))
	{
		return;
	}
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f,Rotation.Yaw,0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection,InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection,InputAxisVector.X);
	}
}

void AAura_PlayerController::CursorTrace()
{
	if (GetAuraAsc() && GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_CursorTrace))
	{
		if (LastFrameActor) LastFrameActor->UnhighlightActor();
		if (ThisFrameActor) ThisFrameActor->UnhighlightActor();
		LastFrameActor = nullptr;
		ThisFrameActor = nullptr;
		return;
	}
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
	if (!CursorHit.bBlockingHit) return;
	
	LastFrameActor = ThisFrameActor;
	ThisFrameActor = CursorHit.GetActor();

	if (LastFrameActor != ThisFrameActor)
	{
		if (LastFrameActor) LastFrameActor->UnhighlightActor();
		if (ThisFrameActor) ThisFrameActor->HighlightActor();
	}
}

UAura_AbilitySystemComponent* AAura_PlayerController::GetAuraAsc()
{
	if (AuraAbilitySystemComponent == nullptr)
	{
		AuraAbilitySystemComponent = Cast<UAura_AbilitySystemComponent>
		(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return AuraAbilitySystemComponent;
}

void AAura_PlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (GetAuraAsc() && GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_InputPressed))
	{
		return;
	}
	
	if (InputTag.MatchesTagExact(FAura_GameplayTags::Get().InputTag_LMB))
	{
		bTargeting = ThisFrameActor ? true : false; 
		bAutoRunning = false; 
	}
	if (GetAuraAsc()) GetAuraAsc()->AbilityInputTagPressed(InputTag);
}

void AAura_PlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (GetAuraAsc() && GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_InputReleased))
	{
		return;
	}
	if (!InputTag.MatchesTagExact(FAura_GameplayTags::Get().InputTag_LMB)) 
	{
		if (GetAuraAsc()) GetAuraAsc()->AbilityInputTagReleased(InputTag);
		return;
	}
	
	if (GetAuraAsc()) GetAuraAsc()->AbilityInputTagReleased(InputTag);
	
	if (!bTargeting && !bIsShiftKeyDown) /*AutoRunning*/
	{
		const APawn* ControlledPawn = GetPawn();
		if (FollowTime <= ShortPressThreshold && ControlledPawn)
		{
			if (UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously
							(this, ControlledPawn->GetActorLocation(), CachedDestination))
			{
				Spline->ClearSplinePoints();
				for (const auto& PointLoc : NavPath->PathPoints)
				{
					Spline->AddSplinePoint(PointLoc, ESplineCoordinateSpace::World);
				}
				CachedDestination = !NavPath->PathPoints.IsEmpty() ? NavPath->PathPoints.Last() : ControlledPawn->GetActorLocation();
				bAutoRunning = true;
			}
			
			if (GetAuraAsc() && !GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_InputPressed))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickNiagaraSystem, CachedDestination);
			}
		}
		FollowTime = 0.f;
		bTargeting = false;
	}
}

void AAura_PlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	if (GetAuraAsc() && GetAuraAsc()->HasMatchingGameplayTag(FAura_GameplayTags::Get().Player_Block_InputHeld))
	{
		return;
	}
	
	if (!InputTag.MatchesTagExact(FAura_GameplayTags::Get().InputTag_LMB)) 
	{
		if (GetAuraAsc()) GetAuraAsc()->AbilityInputTagHeld(InputTag);
		return;
	}
	
	if (bTargeting || bIsShiftKeyDown)
	{
		if (GetAuraAsc()) GetAuraAsc()->AbilityInputTagHeld(InputTag);
	}
	else /*Click and Hold To Move*/
	{
		FollowTime += GetWorld()->GetDeltaSeconds();
		if (CursorHit.bBlockingHit) CachedDestination = CursorHit.ImpactPoint;
		
		if (APawn* ControlledPawn = GetPawn())
		{
			const FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection);
		}
	}
}


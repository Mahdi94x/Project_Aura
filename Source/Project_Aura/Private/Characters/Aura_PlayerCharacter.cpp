// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "Characters/Aura_PlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "Aura_GameplayTags.h"
#include "NiagaraComponent.h"
#include "AbilitySystem/Aura_AbilitySystemComponent.h"
#include "AbilitySystem/Data/LevelUpInfo.h"
#include "AbilitySystem/Debuff/Debuff_NiagaraComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "PlayerController/Aura_PlayerController.h"
#include "PlayerState/Aura_PlayerState.h"
#include "UI/HUD/Aura_HUD.h"

AAura_PlayerCharacter::AAura_PlayerCharacter()
{
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->bDoCollisionTest = false;
	
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>("TopDownCameraComponent");
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;
	
	LevelUpNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("LevelUpNiagaraComponent");
	LevelUpNiagaraComponent->SetupAttachment(GetRootComponent());
	LevelUpNiagaraComponent->bAutoActivate = false;
	
	CharacterClass = ECharacterClass::Elementalist;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f,400.f,0.f);
	
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	
}

void AAura_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//server
	InitializeAbilityActorInfo();
	AddCharacterAbilities();
}

void AAura_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	//client
	InitializeAbilityActorInfo();
}

void AAura_PlayerCharacter::InitializeAbilityActorInfo()
{
	// function from the APawn class to get the player state in the AuraCharacter class
	AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	AuraPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(AuraPlayerState, this);
	
	/*to bind the delegates of the gameplay effect, the character class depend on the ASC class but not vice versa*/
	Cast<UAura_AbilitySystemComponent>(AuraPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	
	AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();
	AttributeSet = AuraPlayerState->GetAttributeSet();
	OnAscRegisteredDelegate.Broadcast(AbilitySystemComponent);
	
	AbilitySystemComponent->RegisterGameplayTagEvent(FAura_GameplayTags::Get().Debuff_Stun, EGameplayTagEventType::NewOrRemoved)
	.AddUObject(this, &AAura_PlayerCharacter::StunTagChanged);
	
	if (AAura_PlayerController* AuraPlayerController = Cast<AAura_PlayerController>(GetController()))
	{
		if (AAura_HUD* AuraHUD = Cast<AAura_HUD>(AuraPlayerController->GetHUD()))
		{
			AuraHUD->InitOverlay(AuraPlayerController, AuraPlayerState, this->AbilitySystemComponent, this->AttributeSet);
		}
	}
	
	this->InitializeDefaultAttributes();
}

void AAura_PlayerCharacter::MulticastLevelUpParticles_Implementation() const
{
	if (LevelUpNiagaraComponent)
	{
		const FVector CameraLocation = TopDownCameraComponent->GetComponentLocation();
		const FVector NiagaraSystemLocation = LevelUpNiagaraComponent->GetComponentLocation();
		const FRotator ToCameraRotation = (CameraLocation - NiagaraSystemLocation).Rotation();
		LevelUpNiagaraComponent->SetWorldRotation(ToCameraRotation);
		LevelUpNiagaraComponent->Activate(true);
	}
}

void AAura_PlayerCharacter::LevelUp_Implementation()
{
	// LevelUp_Implementation() is only called on the server, that why we use a multicast RPC
	MulticastLevelUpParticles();
}

int32 AAura_PlayerCharacter::GetCharacterLevel_Implementation()
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	return AuraPlayerState->GetPlayerStateLevel();
}

int32 AAura_PlayerCharacter::GetXP_Implementation() const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	return AuraPlayerState->GetXP();
}

int32 AAura_PlayerCharacter::FindLevelFromXP_Implementation(int32 InXP) const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	return AuraPlayerState->LevelUpInfo->FindLevelForXP(InXP);
}

int32 AAura_PlayerCharacter::GetAttributePointsReward_Implementation(int32 InLevel) const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->LevelUpInformation[InLevel].AttributePointAward;
}

int32 AAura_PlayerCharacter::GetSpellPointsReward_Implementation(int32 InLevel) const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->LevelUpInformation[InLevel].SpellPointAward;
}

void AAura_PlayerCharacter::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	AuraPlayerState->AddToLevel(InPlayerLevel);
	
	if (UAura_AbilitySystemComponent* AuraAsc = Cast<UAura_AbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		AuraAsc->UpdateAbilityStatuses(AuraPlayerState->GetPlayerStateLevel());
	}
}

void AAura_PlayerCharacter::AddToAttributePoints_Implementation(int32 InAttributePoints)
{
	AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	AuraPlayerState->AddToAttributePoints(InAttributePoints);
}

void AAura_PlayerCharacter::AddToSpellPoints_Implementation(int32 InSpellPoints)
{
	AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	AuraPlayerState->AddToSpellPoints(InSpellPoints);
}

int32 AAura_PlayerCharacter::GetCharacterAttributePoints_Implementation() const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	return AuraPlayerState->GetAttributePoints();
}

int32 AAura_PlayerCharacter::GetCharacterSpellPoints_Implementation() const
{
	const AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	return AuraPlayerState->GetSpellPoints();
}

void AAura_PlayerCharacter::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	Super::StunTagChanged(CallbackTag, NewCount);
}

void AAura_PlayerCharacter::OnRep_Stunned()
{
	if (UAura_AbilitySystemComponent* AuraAsc = Cast<UAura_AbilitySystemComponent>(AbilitySystemComponent))
	{
		const FAura_GameplayTags& GameplayTags = FAura_GameplayTags::Get();
		FGameplayTagContainer BlockedTags;
		
		BlockedTags.AddTag(GameplayTags.Player_Block_CursorTrace);
		BlockedTags.AddTag(GameplayTags.Player_Block_InputHeld);
		BlockedTags.AddTag(GameplayTags.Player_Block_InputPressed);
		BlockedTags.AddTag(GameplayTags.Player_Block_InputReleased);
		
		if (bIsStunned)
		{
			AuraAsc->AddLooseGameplayTags(BlockedTags);
			StunDebuffComponent->Activate();
			
		}
		else
		{
			AuraAsc->RemoveLooseGameplayTags(BlockedTags);
			StunDebuffComponent->Deactivate();
		}
	}
}

void AAura_PlayerCharacter::OnRep_Burned()
{
	if (bIsBurned)
	{
		BurnDebuffComponent->Activate();
	}
	else
	{
		BurnDebuffComponent->Deactivate();
	}
}

void AAura_PlayerCharacter::AddToXP_Implementation(int32 InXP)
{
	AAura_PlayerState* AuraPlayerState = GetPlayerState<AAura_PlayerState>(); 
	check(AuraPlayerState);
	
	AuraPlayerState->AddToXP(InXP);
}

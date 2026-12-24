// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Aura_BaseCharacter.h"
#include "Interaction/PlayerInterface.h"
#include "Aura_PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UNiagaraComponent;

UCLASS()
class PROJECT_AURA_API AAura_PlayerCharacter : public AAura_BaseCharacter, public IPlayerInterface
{
	GENERATED_BODY()
	
public:
	AAura_PlayerCharacter();
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	
	// ~ Begin ICombat Interface
	virtual int32 GetCharacterLevel_Implementation() override;
	// ~ End ICombat Interface
	
	// ~ Begin IPlayer Interface
	virtual void AddToXP_Implementation(int32 InXP) override;
	virtual void LevelUp_Implementation() override;
	virtual int32 GetXP_Implementation() const override;
	virtual int32 FindLevelFromXP_Implementation(int32 InXP) const override;
	virtual int32 GetAttributePointsReward_Implementation(int32 InLevel) const override;
	virtual int32 GetSpellPointsReward_Implementation(int32 InLevel) const override;
	virtual void AddToPlayerLevel_Implementation(int32 InPlayerLevel) override;
	virtual void AddToAttributePoints_Implementation(int32 InAttributePoints) override;
	virtual void AddToSpellPoints_Implementation(int32 InSpellPoints) override;
	virtual int32 GetCharacterAttributePoints_Implementation() const override;
	virtual int32 GetCharacterSpellPoints_Implementation() const override;
	// ~ End IPlayer Interface
	
	virtual void StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount) override;
	virtual void OnRep_Stunned() override;
	virtual void OnRep_Burned() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "LevelUp")
	TObjectPtr<UNiagaraComponent> LevelUpNiagaraComponent;
	
protected: 
	virtual void InitializeAbilityActorInfo() override;
	
private:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastLevelUpParticles() const;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> TopDownCameraComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;
};

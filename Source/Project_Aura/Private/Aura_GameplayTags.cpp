// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "Aura_GameplayTags.h"
#include "GameplayTagsManager.h"

FAura_GameplayTags FAura_GameplayTags::GameplayTags; // Creating the single instance of the native gameplay tags struct

void FAura_GameplayTags::InitializeNativeGameplayTags()
{
	UGameplayTagsManager& TagsManager = UGameplayTagsManager::Get();
	
	 /*
	  *Primary Attributes
	  */
	GameplayTags.Attributes_Primary_Strength =
	    TagsManager.AddNativeGameplayTag(
		FName("Attributes.Primary.Strength"),
		FString("Increases physical damage")
	);

	GameplayTags.Attributes_Primary_Intelligence =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Primary.Intelligence"),
			FString("Increases magical damage")
		);

	GameplayTags.Attributes_Primary_Resilience =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Primary.Resilience"),
			FString("Increases armor and armor penetration")
		);

	GameplayTags.Attributes_Primary_Vigor =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Primary.Vigor"),
			FString("Increases health")
		);
	
	/*
	 *Secondary Attributes
	 */
	GameplayTags.Attributes_Secondary_Armor =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.Armor"),
            FString("Reduces damage taken and improves block chance.")
    );

    GameplayTags.Attributes_Secondary_ArmorPenetration =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.ArmorPenetration"),
            FString("Ignores a percentage of enemy armor")
        );

    GameplayTags.Attributes_Secondary_BlockChance =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.BlockChance"),
            FString("Chance to block incoming attacks")
        );

    GameplayTags.Attributes_Secondary_CriticalHitChance =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.CriticalHitChance"),
            FString("Chance to double damage plus critical hit bonus")
        );

    GameplayTags.Attributes_Secondary_CriticalHitDamage =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.CriticalHitDamage"),
            FString("Bonus damage added when a critical hit is scored")
        );

    GameplayTags.Attributes_Secondary_CriticalHitResistance =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.CriticalHitResistance"),
            FString("Reduces critical hit chance of attacking enemies")
        );

    GameplayTags.Attributes_Secondary_HealthRegeneration =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.HealthRegeneration"),
            FString("Amount of health regenerated every 1 second")
        );

    GameplayTags.Attributes_Secondary_ManaRegeneration =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.ManaRegeneration"),
            FString("Amount of mana regenerated every 1 second")
        );

    GameplayTags.Attributes_Secondary_MaxHealth =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.MaxHealth"),
            FString("Maximum amount of health obtainable")
        );

    GameplayTags.Attributes_Secondary_MaxMana =
        TagsManager.AddNativeGameplayTag(
            FName("Attributes.Secondary.MaxMana"),
            FString("Maximum amount of mana obtainable")
        );
	
	/*
	 *Meta-Attribute
	 */
	GameplayTags.Attributes_Meta_IncomingXP =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Meta.IncomingXP"),
			FString("Incoming XP Meta-Attribute Tag.")
	);
	
	/*
	 *Input Tags
	 */
	GameplayTags.InputTag_LMB =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.LMB"),
			FString("Input Tag for the Left Mouse Button")
		);
	GameplayTags.InputTag_RMB =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.RMB"),
			FString("Input Tag for the Right Mouse Button")
		);
	GameplayTags.InputTag_1 =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.1"),
			FString("Input Tag for Key 1")
		);
		
	GameplayTags.InputTag_2 =
		 TagsManager.AddNativeGameplayTag(
			FName("InputTag.2"),
			FString("Input Tag for Key 2")
		);
	GameplayTags.InputTag_3 =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.3"),
			FString("Input Tag for Key 3")
		);
	GameplayTags.InputTag_4 =
		 TagsManager.AddNativeGameplayTag(
			FName("InputTag.4"),
			FString("Input Tag for Key 4")
		);
	GameplayTags.InputTag_Passive_1 =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.Passive_1"),
			FString("Input Tag for the first passive ability")
		);
	GameplayTags.InputTag_Passive_2 =
		TagsManager.AddNativeGameplayTag(
			FName("InputTag.Passive_2"),
			FString("Input Tag for the second passive ability")
		);
	
	/*
	 *DamageTypes
	 */
	GameplayTags.Damage_Fire =
		 TagsManager.AddNativeGameplayTag(
			FName("DamageTypes.Fire"),
			FString("Fire Damage Type")
		);
	
	GameplayTags.Damage_Arcane =
		 TagsManager.AddNativeGameplayTag(
			FName("DamageTypes.Arcane"),
			FString("Arcane Damage Type")
		);
	
	GameplayTags.Damage_Lightning =
		 TagsManager.AddNativeGameplayTag(
			FName("DamageTypes.Lightning"),
			FString("Lightning Damage Type")
		);
	
	GameplayTags.Damage_Physical =
		 TagsManager.AddNativeGameplayTag(
			FName("DamageTypes.Physical"),
			FString("Physical Damage Type")
		);
	
	/*
	 *Resistances (Extend to SecondaryAttributes)
	 */
	GameplayTags.Attributes_Secondary_FireResistance =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Secondary.FireResistance"),
			FString("Resistance to Fire Damage")
		);
	
	GameplayTags.Attributes_Secondary_ArcaneResistance =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Secondary.ArcaneResistance"),
			FString("Resistance to Arcane Damage") 
		);
	
	GameplayTags.Attributes_Secondary_LightningResistance =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Secondary.LightningResistance"),
			FString("Resistance to Lightning Damage")
		);
	
	GameplayTags.Attributes_Secondary_PhysicalResistance =
		TagsManager.AddNativeGameplayTag(
			FName("Attributes.Secondary.PhysicalResistance"),
			FString("Resistance to Physical Damage")
		);
	
	
	/*
	 *Debuff Types
	 */
	GameplayTags.Debuff_Burn =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Burn"),
			FString("Debuff for fire damage")
		);
	
	GameplayTags.Debuff_Stun =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Stun"),
			FString("Debuff for Lightning damage")
		);
	
	GameplayTags.Debuff_Arcane =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Arcane"),
			FString("Debuff for Arcane damage")
		);
	
	GameplayTags.Debuff_Physical =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Physical"),
			FString("Debuff for Physical damage")
		);
	
	/*
	 *Debuff Magnitudes
	 */
	GameplayTags.Debuff_Damage =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Damage"),
			FString("Debuff Damage")
		);
	
	GameplayTags.Debuff_Chance =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Chance"),
			FString("Debuff Chance")
		);
	
	GameplayTags.Debuff_Frequency =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Frequency"),
			FString("Debuff Frequency")
		);
	
	GameplayTags.Debuff_Duration =
		TagsManager.AddNativeGameplayTag(
			FName("Debuff.Duration"),
			FString("Debuff Duration")
		);
	
	/*
	 *Tags for Abilities
	 */
	GameplayTags.HitReact =
		 TagsManager.AddNativeGameplayTag(
			FName("Effects.HitReact"),
			FString("Tag granted when HitReacting")
		);
	
	/*
	 * Abilities
	 */
	GameplayTags.Abilities_Attack =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Attack"),
			FString("General Attack Ability Tag")
		);
	
	GameplayTags.Abilities_Summon =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Summon"),
			FString("General Summon Ability Tag")
		);
	
	GameplayTags.Abilities_None =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.None"),
			FString("No Ability - Nullptr for ability tags (AssetTags)")
		);
	
	GameplayTags.Abilities_Fire_FireBolt =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Fire.FireBolt"),
			FString("FireBolt Attack Ability Tag")
		);
	
	GameplayTags.Abilities_Lightning_Electrocute =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Lightning.Electrocute"),
			FString("Electrocute Attack Ability Tag")
		);
	
	 /*
	  * Passive Spells
	  */
	GameplayTags.Abilities_Passive_LifeSiphon =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Passive.LifeSiphon"),
			FString("Life Siphon")
		);
	
	GameplayTags.Abilities_Passive_ManaSiphon =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Passive.ManaSiphon"),
			FString("Mana Siphon")
		);
	
	GameplayTags.Abilities_Passive_HaloOfProtection =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Passive.HaloOfProtection"),
			FString("Halo Of Protection")
		);
	
	GameplayTags.Abilities_HitReact =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.HitReact"),
			FString("Hit React Ability")
		);
	
	GameplayTags.Abilities_Status_Locked =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Status.Locked"),
			FString("Locked Status")
		);
	
	GameplayTags.Abilities_Status_Eligible =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Status.Eligible"),
			FString("Eligible Status")
		);
	
	GameplayTags.Abilities_Status_Unlocked =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Status.Unlocked"),
			FString("Unlocked Status")
		);
	
	GameplayTags.Abilities_Status_Equipped =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Status.Equipped"),
			FString("Eligible Status")
		);
	
	GameplayTags.Abilities_Type_Offensive =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Type.Offensive"),
			FString("Offensive Ability Tag")
		);
	
	GameplayTags.Abilities_Type_Passive =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Type.Passive"),
			FString("Passive Ability Tag")
		);
	
	GameplayTags.Abilities_Type_Neutral =
		 TagsManager.AddNativeGameplayTag(
			FName("Abilities.Type.Neutral"),
			FString("Generic Ability Tag")
		);
	
	
	/*
	 * Cooldown
	 */
	GameplayTags.Cooldown_Fire_FireBolt =
		 TagsManager.AddNativeGameplayTag(
			FName("Cooldown.Fire.FireBolt"),
			FString("FireBolt Cooldown Tag")
		);
	
	/*
	 *Event - Montages
	 */
	GameplayTags.Montage_Attack_Weapon =
		 TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.Weapon"),
			FString("Weapon Event - Montage Tag")
		);
	
	GameplayTags.Montage_Attack_RightHand =
		 TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.RightHand"),
			FString("RightHand Event - Montage Tag")
		);
	
	GameplayTags.Montage_Attack_LeftHand =
		 TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.LeftHand"),
			FString("LeftHand Event - Montage Tag")
		);
	
	GameplayTags.Montage_Attack_RightTail = 
		TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.RightTail"),
			FString("RightTail Event - Montage Tag")
		);
	
	GameplayTags.Montage_Attack_LeftTail = 
		TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.LeftTail"),
			FString("LeftTail Event - Montage Tag")
		);
	
	GameplayTags.Montage_Attack_Summon = 
		TagsManager.AddNativeGameplayTag(
			FName("Montage.Attack.Summon"),
			FString("Summon Event - Montage Tag")
		);
	
	/*
	 *CombatSocket
	 */
	GameplayTags.CombatSocket_Weapon =
		 TagsManager.AddNativeGameplayTag(
			FName("CombatSocket.Weapon"),
			FString("Socket Tag if the enemy is using a weapon")
		);
	
	GameplayTags.CombatSocket_RightHand =
		 TagsManager.AddNativeGameplayTag(
			FName("CombatSocket.RightHand"),
			FString("Socket Tag if the enemy is using the right hand")
		);
	
	GameplayTags.CombatSocket_LeftHand =
		TagsManager.AddNativeGameplayTag(
			FName("CombatSocket.LeftHand"),
			FString("Socket Tag if the enemy is using the left hand")
		);
	
	GameplayTags.CombatSocket_Tail = 
		TagsManager.AddNativeGameplayTag(
			FName("CombatSocket.Tail"),
			FString("Socket Tag if the enemy is using a tail")
		);
	
	/*
	 *Player Tags
	 */
	GameplayTags.Player_Block_CursorTrace = 
		TagsManager.AddNativeGameplayTag(
			FName("Player.Block.CursorTrace"),
			FString("Block tracing under the cursor")
		);
	
	GameplayTags.Player_Block_InputHeld = 
		TagsManager.AddNativeGameplayTag(
			FName("Player.Block.InputHeld"),
			FString("Block input held callback for input")
		);
	
	GameplayTags.Player_Block_InputPressed = 
		TagsManager.AddNativeGameplayTag(
			FName("Player.Block.InputPressed"),
			FString("Block input pressed callback for input")
		);
	
	GameplayTags.Player_Block_InputReleased = 
		TagsManager.AddNativeGameplayTag(
			FName("Player.Block.InputReleased"),
			FString("Block input released callback for input")
		);
	
	/*
	 *Mapping Damage Types to Resistances Tags
	 */
	GameplayTags.DamageToResistancesTagsMap.Add
	(GameplayTags.Damage_Fire, GameplayTags.Attributes_Secondary_FireResistance);
	
	GameplayTags.DamageToResistancesTagsMap.Add
	(GameplayTags.Damage_Arcane, GameplayTags.Attributes_Secondary_ArcaneResistance);
	
	GameplayTags.DamageToResistancesTagsMap.Add
	(GameplayTags.Damage_Lightning, GameplayTags.Attributes_Secondary_LightningResistance);
	
	GameplayTags.DamageToResistancesTagsMap.Add
	(GameplayTags.Damage_Physical, GameplayTags.Attributes_Secondary_PhysicalResistance);
	
	/*
	 *Mapping Damage Types to debuffs Tags
	 */
	GameplayTags.DamageToDebuffTagsMap.Add
	(GameplayTags.Damage_Fire, GameplayTags.Debuff_Burn);
	
	GameplayTags.DamageToDebuffTagsMap.Add
	(GameplayTags.Damage_Lightning, GameplayTags.Debuff_Stun);
	
	GameplayTags.DamageToDebuffTagsMap.Add
	(GameplayTags.Damage_Arcane, GameplayTags.Debuff_Arcane);
	
	GameplayTags.DamageToDebuffTagsMap.Add
	(GameplayTags.Damage_Physical, GameplayTags.Debuff_Physical);
}

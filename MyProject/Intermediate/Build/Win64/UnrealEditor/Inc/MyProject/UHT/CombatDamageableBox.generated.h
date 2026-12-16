// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_Combat/Gameplay/CombatDamageableBox.h"

#ifdef MYPROJECT_CombatDamageableBox_generated_h
#error "CombatDamageableBox.generated.h already included, missing '#pragma once' in CombatDamageableBox.h"
#endif
#define MYPROJECT_CombatDamageableBox_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ACombatDamageableBox *****************************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_CALLBACK_WRAPPERS
struct Z_Construct_UClass_ACombatDamageableBox_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_ACombatDamageableBox(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ACombatDamageableBox_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_ACombatDamageableBox(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ACombatDamageableBox, AActor, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_ACombatDamageableBox) \
	DECLARE_SERIALIZER(ACombatDamageableBox) \
	[[deprecated("Do not call _getUObject(), use Cast.")]] virtual UObject* _getUObject() const override { return const_cast<ACombatDamageableBox*>(this); }


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ACombatDamageableBox(ACombatDamageableBox&&) = delete; \
	ACombatDamageableBox(const ACombatDamageableBox&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACombatDamageableBox); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACombatDamageableBox); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ACombatDamageableBox) \
	NO_API virtual ~ACombatDamageableBox();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_14_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_CALLBACK_WRAPPERS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h_17_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ACombatDamageableBox;

// ********** End Class ACombatDamageableBox *******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatDamageableBox_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_Combat/CombatGameMode.h"

#ifdef MYPROJECT_CombatGameMode_generated_h
#error "CombatGameMode.generated.h already included, missing '#pragma once' in CombatGameMode.h"
#endif
#define MYPROJECT_CombatGameMode_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ACombatGameMode **********************************************************
struct Z_Construct_UClass_ACombatGameMode_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_ACombatGameMode(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_16_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ACombatGameMode_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_ACombatGameMode(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ACombatGameMode, AGameModeBase, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_ACombatGameMode) \
	DECLARE_SERIALIZER(ACombatGameMode)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_16_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ACombatGameMode(ACombatGameMode&&) = delete; \
	ACombatGameMode(const ACombatGameMode&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACombatGameMode); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACombatGameMode); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ACombatGameMode) \
	NO_API virtual ~ACombatGameMode();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_13_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_16_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ACombatGameMode;

// ********** End Class ACombatGameMode ************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_CombatGameMode_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

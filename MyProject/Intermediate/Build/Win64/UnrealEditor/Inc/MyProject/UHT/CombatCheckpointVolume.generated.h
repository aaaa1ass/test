// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_Combat/Gameplay/CombatCheckpointVolume.h"

#ifdef MYPROJECT_CombatCheckpointVolume_generated_h
#error "CombatCheckpointVolume.generated.h already included, missing '#pragma once' in CombatCheckpointVolume.h"
#endif
#define MYPROJECT_CombatCheckpointVolume_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;
class UPrimitiveComponent;
struct FHitResult;

// ********** Begin Class ACombatCheckpointVolume **************************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnOverlap);


struct Z_Construct_UClass_ACombatCheckpointVolume_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_ACombatCheckpointVolume(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ACombatCheckpointVolume_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_ACombatCheckpointVolume(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ACombatCheckpointVolume, AActor, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_ACombatCheckpointVolume) \
	DECLARE_SERIALIZER(ACombatCheckpointVolume)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ACombatCheckpointVolume(ACombatCheckpointVolume&&) = delete; \
	ACombatCheckpointVolume(const ACombatCheckpointVolume&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACombatCheckpointVolume); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACombatCheckpointVolume); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ACombatCheckpointVolume) \
	NO_API virtual ~ACombatCheckpointVolume();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_11_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h_14_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ACombatCheckpointVolume;

// ********** End Class ACombatCheckpointVolume ****************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Gameplay_CombatCheckpointVolume_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

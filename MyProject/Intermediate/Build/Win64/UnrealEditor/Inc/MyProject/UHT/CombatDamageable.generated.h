// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_Combat/Interfaces/CombatDamageable.h"

#ifdef MYPROJECT_CombatDamageable_generated_h
#error "CombatDamageable.generated.h already included, missing '#pragma once' in CombatDamageable.h"
#endif
#define MYPROJECT_CombatDamageable_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;

// ********** Begin Interface UCombatDamageable ****************************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execNotifyDanger); \
	DECLARE_FUNCTION(execApplyHealing); \
	DECLARE_FUNCTION(execHandleDeath); \
	DECLARE_FUNCTION(execApplyDamage);


struct Z_Construct_UClass_UCombatDamageable_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_UCombatDamageable(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	MYPROJECT_API UCombatDamageable(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	UCombatDamageable(UCombatDamageable&&) = delete; \
	UCombatDamageable(const UCombatDamageable&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(MYPROJECT_API, UCombatDamageable); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UCombatDamageable); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UCombatDamageable) \
	virtual ~UCombatDamageable() = default;


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_GENERATED_UINTERFACE_BODY() \
private: \
	friend struct ::Z_Construct_UClass_UCombatDamageable_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_UCombatDamageable(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(UCombatDamageable, UInterface, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Interface), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_UCombatDamageable) \
	DECLARE_SERIALIZER(UCombatDamageable)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_GENERATED_BODY \
	PRAGMA_DISABLE_DEPRECATION_WARNINGS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_GENERATED_UINTERFACE_BODY() \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_ENHANCED_CONSTRUCTORS \
private: \
	PRAGMA_ENABLE_DEPRECATION_WARNINGS


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_INCLASS_IINTERFACE_NO_PURE_DECLS \
protected: \
	virtual ~ICombatDamageable() {} \
public: \
	typedef UCombatDamageable UClassType; \
	typedef ICombatDamageable ThisClass; \
	[[deprecated("Do not call _getUObject(), use Cast.")]] virtual UObject* _getUObject() const { return nullptr; }


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_15_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_23_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h_18_INCLASS_IINTERFACE_NO_PURE_DECLS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UCombatDamageable;

// ********** End Interface UCombatDamageable ******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_Combat_Interfaces_CombatDamageable_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

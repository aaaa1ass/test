// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_SideScrolling/Interfaces/SideScrollingInteractable.h"

#ifdef MYPROJECT_SideScrollingInteractable_generated_h
#error "SideScrollingInteractable.generated.h already included, missing '#pragma once' in SideScrollingInteractable.h"
#endif
#define MYPROJECT_SideScrollingInteractable_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;

// ********** Begin Interface USideScrollingInteractable *******************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execInteraction);


struct Z_Construct_UClass_USideScrollingInteractable_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_USideScrollingInteractable(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	MYPROJECT_API USideScrollingInteractable(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USideScrollingInteractable(USideScrollingInteractable&&) = delete; \
	USideScrollingInteractable(const USideScrollingInteractable&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(MYPROJECT_API, USideScrollingInteractable); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USideScrollingInteractable); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USideScrollingInteractable) \
	virtual ~USideScrollingInteractable() = default;


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_GENERATED_UINTERFACE_BODY() \
private: \
	friend struct ::Z_Construct_UClass_USideScrollingInteractable_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_USideScrollingInteractable(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USideScrollingInteractable, UInterface, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Interface), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_USideScrollingInteractable) \
	DECLARE_SERIALIZER(USideScrollingInteractable)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_GENERATED_BODY \
	PRAGMA_DISABLE_DEPRECATION_WARNINGS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_GENERATED_UINTERFACE_BODY() \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_ENHANCED_CONSTRUCTORS \
private: \
	PRAGMA_ENABLE_DEPRECATION_WARNINGS


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_INCLASS_IINTERFACE_NO_PURE_DECLS \
protected: \
	virtual ~ISideScrollingInteractable() {} \
public: \
	typedef USideScrollingInteractable UClassType; \
	typedef ISideScrollingInteractable ThisClass; \
	[[deprecated("Do not call _getUObject(), use Cast.")]] virtual UObject* _getUObject() const { return nullptr; }


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_13_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_24_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h_16_INCLASS_IINTERFACE_NO_PURE_DECLS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USideScrollingInteractable;

// ********** End Interface USideScrollingInteractable *********************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_Interfaces_SideScrollingInteractable_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

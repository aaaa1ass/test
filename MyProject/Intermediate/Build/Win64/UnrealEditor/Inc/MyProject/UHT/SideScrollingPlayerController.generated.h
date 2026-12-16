// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_SideScrolling/SideScrollingPlayerController.h"

#ifdef MYPROJECT_SideScrollingPlayerController_generated_h
#error "SideScrollingPlayerController.generated.h already included, missing '#pragma once' in SideScrollingPlayerController.h"
#endif
#define MYPROJECT_SideScrollingPlayerController_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;

// ********** Begin Class ASideScrollingPlayerController *******************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnPawnDestroyed);


struct Z_Construct_UClass_ASideScrollingPlayerController_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_ASideScrollingPlayerController(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASideScrollingPlayerController_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_ASideScrollingPlayerController(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASideScrollingPlayerController, APlayerController, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_ASideScrollingPlayerController) \
	DECLARE_SERIALIZER(ASideScrollingPlayerController)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ASideScrollingPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASideScrollingPlayerController(ASideScrollingPlayerController&&) = delete; \
	ASideScrollingPlayerController(const ASideScrollingPlayerController&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASideScrollingPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASideScrollingPlayerController); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ASideScrollingPlayerController) \
	NO_API virtual ~ASideScrollingPlayerController();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_19_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h_22_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASideScrollingPlayerController;

// ********** End Class ASideScrollingPlayerController *********************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_SideScrollingPlayerController_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

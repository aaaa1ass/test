// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MyProjectPlayerController.h"

#ifdef MYPROJECT_MyProjectPlayerController_generated_h
#error "MyProjectPlayerController.generated.h already included, missing '#pragma once' in MyProjectPlayerController.h"
#endif
#define MYPROJECT_MyProjectPlayerController_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class AMyProjectPlayerController ***********************************************
struct Z_Construct_UClass_AMyProjectPlayerController_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_AMyProjectPlayerController(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_20_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_AMyProjectPlayerController_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_AMyProjectPlayerController(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(AMyProjectPlayerController, APlayerController, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_AMyProjectPlayerController) \
	DECLARE_SERIALIZER(AMyProjectPlayerController)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_20_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API AMyProjectPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	AMyProjectPlayerController(AMyProjectPlayerController&&) = delete; \
	AMyProjectPlayerController(const AMyProjectPlayerController&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AMyProjectPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AMyProjectPlayerController); \
	DEFINE_ABSTRACT_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(AMyProjectPlayerController) \
	NO_API virtual ~AMyProjectPlayerController();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_17_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_20_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_20_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h_20_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AMyProjectPlayerController;

// ********** End Class AMyProjectPlayerController *************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectPlayerController_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

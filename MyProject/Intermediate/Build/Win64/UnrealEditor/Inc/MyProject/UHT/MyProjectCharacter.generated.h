// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MyProjectCharacter.h"

#ifdef MYPROJECT_MyProjectCharacter_generated_h
#error "MyProjectCharacter.generated.h already included, missing '#pragma once' in MyProjectCharacter.h"
#endif
#define MYPROJECT_MyProjectCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class AMyProjectCharacter ******************************************************
#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execDoJumpEnd); \
	DECLARE_FUNCTION(execDoJumpStart); \
	DECLARE_FUNCTION(execDoLook); \
	DECLARE_FUNCTION(execDoMove);


struct Z_Construct_UClass_AMyProjectCharacter_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_AMyProjectCharacter(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_AMyProjectCharacter_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_AMyProjectCharacter(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(AMyProjectCharacter, ACharacter, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_AMyProjectCharacter) \
	DECLARE_SERIALIZER(AMyProjectCharacter)


#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	AMyProjectCharacter(AMyProjectCharacter&&) = delete; \
	AMyProjectCharacter(const AMyProjectCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AMyProjectCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AMyProjectCharacter); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(AMyProjectCharacter) \
	NO_API virtual ~AMyProjectCharacter();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_22_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h_25_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AMyProjectCharacter;

// ********** End Class AMyProjectCharacter ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_MyProjectCharacter_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

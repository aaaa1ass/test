// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Variant_SideScrolling/AI/SideScrollingNPC.h"

#ifdef MYPROJECT_SideScrollingNPC_generated_h
#error "SideScrollingNPC.generated.h already included, missing '#pragma once' in SideScrollingNPC.h"
#endif
#define MYPROJECT_SideScrollingNPC_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ASideScrollingNPC ********************************************************
struct Z_Construct_UClass_ASideScrollingNPC_Statics;
MYPROJECT_API UClass* Z_Construct_UClass_ASideScrollingNPC(ETypeConstructPhase);

#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_19_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASideScrollingNPC_Statics; \
	friend MYPROJECT_API UClass* ::Z_Construct_UClass_ASideScrollingNPC(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASideScrollingNPC, ACharacter, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/MyProject"), Z_Construct_UClass_ASideScrollingNPC) \
	DECLARE_SERIALIZER(ASideScrollingNPC) \
	[[deprecated("Do not call _getUObject(), use Cast.")]] virtual UObject* _getUObject() const override { return const_cast<ASideScrollingNPC*>(this); }


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_19_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASideScrollingNPC(ASideScrollingNPC&&) = delete; \
	ASideScrollingNPC(const ASideScrollingNPC&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASideScrollingNPC); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASideScrollingNPC); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ASideScrollingNPC) \
	NO_API virtual ~ASideScrollingNPC();


#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_16_PROLOG
#define FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_19_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_19_INCLASS_NO_PURE_DECLS \
	FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h_19_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASideScrollingNPC;

// ********** End Class ASideScrollingNPC **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Desktop_Project_test_MyProject_Source_MyProject_Variant_SideScrolling_AI_SideScrollingNPC_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS

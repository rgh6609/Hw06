// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

//DECLARE_LOG_CATEGORY_EXTERN(LogSparta, Warning, All);

UCLASS()
class HOOMWARK06_API AItem : public AActor
{
	GENERATED_BODY()

public:
	
	AItem();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Item|Components")
	UStaticMeshComponent* StaticMeshComp;

	//virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	//virtual void Destroyed() override;
	//virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Item|Properties")
	float RotationSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Properties")
	float MoveSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Properties")//EditInstanceOnly
	float MaxRange;
	FVector StartLocation;

};

//생성자 - 메모리생김. 딱한번호출
// PostInitaializeComponents() - 컴포넌트가 완성된 직후 호출 , 컴포넌트끼리 데이터 주고받기, 상호작용
//  Beginplay() - 배치 (Spawn) 직후
// Tick(float Deltatime) - 매 프레임마다 호출됨
// Destoyed() - 삭제 되기 직전에 호출
// EndPlay() - 모든거 포함 ( 게임종료) , 파괴 (Destroyed()), 레벨 전환

// Fill out your copyright notice in the Description page of Project Settings.


#include "Item.h"

//DEFINE_LOG_CATEGORY(LogSparta);

AItem::AItem()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	
	//EditAnywehere로 설정필요없음
	/*	static ConstructorHelpers::FObjectFinder<UStaticMesh>MeshAsset(TEXT("/Game/Resources/Props/MaterialSphere.MaterialSphere"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
    }

	static  ConstructorHelpers::FObjectFinder<UMaterial>MaterialAsset(TEXT("/Game/Resources/Materials/M_Brick_Clay_Old.M_Brick_Clay_Old"));
		if (MaterialAsset.Succeeded())
		{
			StaticMeshComp->SetMaterial(0,MaterialAsset.Object);
	}*/

		PrimaryActorTick.bCanEverTick = true;
		RotationSpeed = 1080.0f;
		MoveSpeed = 200.0f;
		MaxRange = 500.0f;
}
//LifeCycle
/*void  AItem::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	UE_LOG(LogSparta, Warning, TEXT("%s PostInitializeComponents"), *GetName());
}*/

void AItem::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(300.0f, 300.0f, 100.0f));
	SetActorRotation(FRotator(0.0f, 90.0f, 0.0f)); // pitch(y축), yaw(x축), roll(z축)
	SetActorScale3D(FVector(2.0f));
	StartLocation = GetActorLocation();

	/*FVector NewLocation(300.0f, 200.0f, 100.0f);
	FRotator NewRotation(0.0f, 90.0f, 0.0f);
	FVector NewScale(2.f);
	
	FTransform NewTransform(NewRotation, NewLocation, NewScale);
	
	SetActorTransform(NewTransform);*/
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
	 AddActorLocalRotation(FRotator(0.0f, 0.0f, RotationSpeed * DeltaTime));
	}
	if (!FMath::IsNearlyZero(MoveSpeed))
	{
		AddActorWorldOffset(FVector(MoveSpeed * DeltaTime,0.0f, 0.0f));
	}
	float DistanceMoved = FVector::Dist(StartLocation, GetActorLocation());
	if (DistanceMoved >= MaxRange)
	{
		MoveSpeed = -MoveSpeed;
	}
}
 
/*void AItem::Destroyed()
{
	UE_LOG(LogSparta, Warning, TEXT("%s Destroyed"), *GetName());
	Super::Destroyed();
}

void AItem::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogSparta, Warning, TEXT("%s EndPlay"), *GetName());
	Super::EndPlay(EndPlayReason);

}*/
//생성자 - 메모리생김. 딱한번호출
// PostInitaializeComponents() - 컴포넌트가 완성된 직후 호출 , 컴포넌트끼리 데이터 주고받기, 상호작용
//  Beginplay() - 배치 (Spawn) 직후
// Tick(float Deltime) - 매 프레임마다 호출됨
// Destoyed() - 삭제 되기 직전에 호출
// EndPlay() - 모든거 포함 ( 게임종료) , 파괴 (Destroyed()), 레벨 전환


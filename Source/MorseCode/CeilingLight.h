#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CeilingLight.generated.h"

class UStaticMeshComponent;
class USpotLightComponent;
class UAudioComponent;
class UCurveFloat;
class UTimelineComponent;

UCLASS()
class MORSECODE_API ACeilingLight : public AActor
{
	GENERATED_BODY()
	
public:	
	ACeilingLight();

protected:
	virtual void BeginPlay() override;

	/** Base mesh for the light */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Light")
	UStaticMeshComponent* lightMesh;

	/** The spot light that provides the light */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Light")
	USpotLightComponent* pointLight;

	/** The ongoing humming sound effect that continously plays */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Light")
	UAudioComponent* lightHummingSFX;

	/** Flicking sound effect that plays at a random interval */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Light")
	UAudioComponent* lightFlickingSFX;

	/** Float curve that is in time with the flickering SFX so the flickering syncs up with the SFX */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Light")
	UCurveFloat* lightFlickerCurve;

	/** Timeline component responsible for the flickering animation */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light")
	UTimelineComponent* flickerTimeline;

	/** The light intensity, is set on BeginPlay, as a float */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Light")
	float lightIntensity;

	/** The minimum time before the next flickering, as a float */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Light")
	float minIdleTime;

	/** The maximum time before the next flickering, as a float */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Light")
	float maxIdleTime;

	/** Called by the timeline component to animate the flickering */
	UFUNCTION(BlueprintCallable)
	void OnFlickerUpdate(float value);

	/** Called at the end of the timeline and calls SetupNextFlicker */
	UFUNCTION(BlueprintCallable)
	void OnFlickerFinished();

	/** Called by a timer based on the min and max idle times to start the flickering animation */
	UFUNCTION(BlueprintCallable)
	void StartFlicker();

	/** Sets a timer based on the min and max idle times and calls StartFlicker */
	UFUNCTION(BlueprintCallable)
	void SetupNextFlicker();

	FTimerHandle FlickerTimerHandle;
};

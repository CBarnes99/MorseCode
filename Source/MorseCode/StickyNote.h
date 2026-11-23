#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "I_Interactable.h"
#include "StickyNote.generated.h"

UENUM(BlueprintType)
enum class E_StickyNoteState : uint8
{
	Held UMETA(DisplayName = "Held"),
	Placed UMETA(DisplayName = "Placed")
};

class UStaticMeshComponent;
class UWidgetComponent;

UCLASS()
class MORSECODE_API AStickyNote : public AActor, public II_Interactable
{
	GENERATED_BODY()
	
public:

	AStickyNote();

	/** 
		Changes the state of the sticky note
		@param newState The new state, as an E_StickyNoteState
	*/
	UFUNCTION(BlueprintCallable)
	void SetNoteState(E_StickyNoteState newState);

	/** Called from the player to start or stop typing on the sticky note */
	UFUNCTION(BlueprintCallable)
	void ToggleTyping();

protected:

	/** The mesh used for the sticky note */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* stickyNoteMesh;

	/** Widget component that holds UI_StickyNoteText widget */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UWidgetComponent* widgetComp;

	/** The current state for the sticky note */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	E_StickyNoteState currentState;

	/** The array of all the sticky note meshes, mesh set on construction */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<UStaticMesh*> stickNoteMeshes;

	/** The distance away from the players camera */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector heldOffset;

	/** A check to see if the player is currently typing on this sticky note */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsTyping;

	/** Reference to the player controller, used to get the camera location to position the sticky note */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	APlayerController* playerController;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	virtual void Interact(AActor* interactor) override;
};

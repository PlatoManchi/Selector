#pragma once

#include "CoreMinimal.h"
#include "Framework/Application/IInputProcessor.h"

class SWindow;

/**
 * Works around lost mouse releases on Linux. FLinuxApplication drops mouse events addressed to a window
 * that no longer exists. Graph action menus (Add Entry, Add Condition, ...) perform their action and close
 * on mouse down, so the release goes to the destroyed menu window and is dropped. Slate then keeps the
 * left button pressed: right-clicks stop opening context menus and sub-nodes follow the mouse until the
 * next click.
 *
 * When a left press starts in a menu window and that window is gone while Slate still reports the left
 * button held, this sends Slate the missing release and consumes it, so it is not routed to any widget.
 * All other input passes through untouched.
 */
class FSelectorLostMouseReleaseProcessor : public IInputProcessor
{
public:
	// ~ IInputProcessor Begin
	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override;
	virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override;
	virtual bool HandleMouseButtonUpEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override;
	virtual const TCHAR* GetDebugName() const override { return TEXT("SelectorLostMouseReleaseProcessor"); }
	// ~ IInputProcessor End

private:
	/** Menu window the current left press started in. */
	TWeakPtr<SWindow> PressedMenuWindow;

	/** True from a left press in a menu window until its release arrives or is sent. */
	bool bTrackingMenuPress = false;

	/** True while this processor sends the missing release, so it can consume it. */
	bool bSendingRelease = false;
};

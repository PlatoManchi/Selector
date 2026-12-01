#include "SelectorLostMouseReleaseProcessor.h"

#include "Framework/Application/SlateApplication.h"
#include "Layout/WidgetPath.h"
#include "Misc/ScopeExit.h"
#include "Widgets/SWindow.h"

bool FSelectorLostMouseReleaseProcessor::HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent)
{
	if (MouseEvent.GetEffectingButton() != EKeys::LeftMouseButton)
	{
		return false;
	}

	bTrackingMenuPress = false;
	PressedMenuWindow.Reset();

	const FWidgetPath PathUnderMouse = SlateApp.LocateWindowUnderMouse(
		MouseEvent.GetScreenSpacePosition(), SlateApp.GetInteractiveTopLevelWindows(), /*bIgnoreEnabledStatus*/ true, MouseEvent.GetUserIndex());
	if (PathUnderMouse.IsValid())
	{
		// Menus are child windows, so take the deepest window under the mouse.
		const TSharedRef<SWindow> Window = PathUnderMouse.GetDeepestWindow();
		if (Window->GetType() == EWindowType::Menu)
		{
			PressedMenuWindow = Window;
			bTrackingMenuPress = true;
		}
	}

	// Never consumes the press.
	return false;
}

bool FSelectorLostMouseReleaseProcessor::HandleMouseButtonUpEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent)
{
	if (MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		// The release arrived (or is the one sent from Tick): nothing left to fix.
		bTrackingMenuPress = false;
		PressedMenuWindow.Reset();
	}

	// Consume only the release sent from Tick; Slate has already updated its pressed buttons by now.
	return bSendingRelease;
}

void FSelectorLostMouseReleaseProcessor::Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor)
{
	if (!bTrackingMenuPress)
	{
		return;
	}

	// While the menu is still open, its release is delivered normally.
	const TSharedPtr<SWindow> MenuWindow = PressedMenuWindow.Pin();
	if (MenuWindow.IsValid() && MenuWindow->IsVisible())
	{
		return;
	}

	bTrackingMenuPress = false;
	PressedMenuWindow.Reset();

	if (!SlateApp.GetPressedMouseButtons().Contains(EKeys::LeftMouseButton))
	{
		return;
	}

	// The menu closed during the press, so the platform will drop the release. Send it now.
	bSendingRelease = true;
	ON_SCOPE_EXIT { bSendingRelease = false; };
	SlateApp.OnMouseUp(EMouseButtons::Left);
}

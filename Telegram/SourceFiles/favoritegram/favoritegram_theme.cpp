/*
This file is part of FavoriteGram, a custom fork of Telegram Desktop.
*/
#include "favoritegram/favoritegram_theme.h"

#include "window/themes/window_theme.h"

namespace FavoriteGram {
namespace {

struct M3Tokens {
	const char *surface;
	const char *surfaceContainerLow;
	const char *surfaceContainer;
	const char *surfaceContainerHigh;
	const char *surfaceContainerHighest;
	const char *primary;
	const char *onPrimary;
	const char *primaryContainer;
	const char *onPrimaryContainer;
	const char *secondaryContainer;
	const char *onSurface;
	const char *onSurfaceVariant;
	const char *outline;
	const char *error;
};

constexpr M3Tokens kPresets[] = {
	// 0: Lavender (Material 3 Baseline Dark — m3.material.io)
	{
		.surface = "#141218",
		.surfaceContainerLow = "#1D1B20",
		.surfaceContainer = "#211F26",
		.surfaceContainerHigh = "#2B2930",
		.surfaceContainerHighest = "#36343B",
		.primary = "#D0BCFF",
		.onPrimary = "#381E72",
		.primaryContainer = "#4F378B",
		.onPrimaryContainer = "#EADDFF",
		.secondaryContainer = "#4A4458",
		.onSurface = "#E6E0E9",
		.onSurfaceVariant = "#CAC4D0",
		.outline = "#49454F",
		.error = "#F2B8B5",
	},
	// 1: Teal / Ocean (M3 Tonal)
	{
		.surface = "#0E1415",
		.surfaceContainerLow = "#171D1E",
		.surfaceContainer = "#1B2122",
		.surfaceContainerHigh = "#252B2C",
		.surfaceContainerHighest = "#303637",
		.primary = "#80D4DF",
		.onPrimary = "#00363D",
		.primaryContainer = "#004F58",
		.onPrimaryContainer = "#9CF0FB",
		.secondaryContainer = "#334B4E",
		.onSurface = "#DDE4E5",
		.onSurfaceVariant = "#BFC8CA",
		.outline = "#3F484A",
		.error = "#FFB4AB",
	},
	// 2: Rose / Expressive (M3 Expressive)
	{
		.surface = "#191113",
		.surfaceContainerLow = "#22191B",
		.surfaceContainer = "#261D1F",
		.surfaceContainerHigh = "#31282A",
		.surfaceContainerHighest = "#3C3235",
		.primary = "#FFB1C8",
		.onPrimary = "#5E1133",
		.primaryContainer = "#7B2949",
		.onPrimaryContainer = "#FFD9E2",
		.secondaryContainer = "#5B3F47",
		.onSurface = "#EFE0E2",
		.onSurfaceVariant = "#D5C2C6",
		.outline = "#514347",
		.error = "#FFB4AB",
	},
	// 3: Sage / Emerald (M3 Nature)
	{
		.surface = "#101410",
		.surfaceContainerLow = "#181D18",
		.surfaceContainer = "#1C211C",
		.surfaceContainerHigh = "#272B26",
		.surfaceContainerHighest = "#313630",
		.primary = "#A1D39A",
		.onPrimary = "#0A390F",
		.primaryContainer = "#235024",
		.onPrimaryContainer = "#BCF0B4",
		.secondaryContainer = "#3A4B38",
		.onSurface = "#E0E4DC",
		.onSurfaceVariant = "#C2C9BD",
		.outline = "#424940",
		.error = "#FFB4AB",
	},
};

} // namespace

QString MaterialYou3PresetName(int preset) {
	switch (preset) {
	case 1: return u"Teal Ocean"_q;
	case 2: return u"Rose Expressive"_q;
	case 3: return u"Sage Nature"_q;
	default: return u"Lavender (M3 Baseline)"_q;
	}
}

QByteArray BuildMaterialYou3Palette(int preset) {
	const auto idx = (preset >= 0 && preset < 4) ? preset : 0;
	const auto &t = kPresets[idx];

	const auto line = [](const char *key, const char *val) {
		return QByteArray(key) + ": " + val + ";\n";
	};

	QByteArray p;
	p.reserve(4096);

	// Base surfaces (Material You 3 tonal elevation)
	p += line("windowBg", t.surface);
	p += line("windowFg", t.onSurface);
	p += line("windowBgOver", t.surfaceContainerHigh);
	p += line("windowBgRipple", t.surfaceContainerHighest);
	p += line("windowFgOver", t.onSurface);
	p += line("windowSubTextFg", t.onSurfaceVariant);
	p += line("windowSubTextFgOver", t.onSurface);
	p += line("windowBoldFg", t.onSurface);
	p += line("windowBoldFgOver", t.onSurface);
	p += line("windowBgActive", t.primary);
	p += line("windowFgActive", t.onPrimary);
	p += line("windowActiveTextFg", t.primary);
	p += line("windowShadowFg", "#000000");
	p += line("shadowFg", "#00000030");

	// Dividers & borders
	p += line("menuBg", t.surfaceContainer);
	p += line("menuBgOver", t.surfaceContainerHigh);
	p += line("menuBgRipple", t.surfaceContainerHighest);
	p += line("menuIconFg", t.onSurfaceVariant);
	p += line("menuIconFgOver", t.primary);
	p += line("menuSubmenuArrowFg", t.onSurfaceVariant);
	p += line("menuFgDisabled", t.outline);
	p += line("menuSeparatorFg", t.outline);

	// Title bar & scrollbars
	p += line("titleBg", t.surface);
	p += line("titleBgActive", t.surface);
	p += line("titleFg", t.onSurfaceVariant);
	p += line("titleFgActive", t.onSurface);
	p += line("titleButtonBg", t.surface);
	p += line("titleButtonBgOver", t.surfaceContainerHigh);
	p += line("titleButtonBgActive", t.surface);
	p += line("titleButtonBgActiveOver", t.surfaceContainerHigh);

	// Dialogs / Chat list
	p += line("dialogsBg", t.surface);
	p += line("dialogsBgOver", t.surfaceContainerLow);
	p += line("dialogsBgRipple", t.surfaceContainerHigh);
	p += line("dialogsBgActive", t.secondaryContainer);
	p += line("dialogsNameFg", t.onSurface);
	p += line("dialogsNameFgOver", t.onSurface);
	p += line("dialogsNameFgActive", t.onPrimaryContainer);
	p += line("dialogsTextFg", t.onSurfaceVariant);
	p += line("dialogsTextFgOver", t.onSurface);
	p += line("dialogsTextFgActive", t.onPrimaryContainer);
	p += line("dialogsDateFg", t.onSurfaceVariant);
	p += line("dialogsDateFgOver", t.onSurface);
	p += line("dialogsDateFgActive", t.onPrimaryContainer);
	p += line("dialogsUnreadBg", t.primary);
	p += line("dialogsUnreadFg", t.onPrimary);
	p += line("dialogsUnreadBgMuted", t.surfaceContainerHighest);
	p += line("dialogsUnreadFgMuted", t.onSurfaceVariant);

	// Chat header & compose area
	p += line("topBarBg", t.surfaceContainerLow);
	p += line("historyComposeAreaBg", t.surfaceContainer);
	p += line("historyComposeAreaFg", t.onSurface);
	p += line("historyComposeAreaFgService", t.onSurfaceVariant);
	p += line("historyComposeIconFg", t.onSurfaceVariant);
	p += line("historyComposeIconFgOver", t.primary);
	p += line("historySendIconFg", t.primary);
	p += line("historySendIconFgOver", t.onPrimaryContainer);
	p += line("historyReplyBg", t.surfaceContainer);
	p += line("historyReplyIconFg", t.primary);
	p += line("historyReplyCancelFg", t.onSurfaceVariant);
	p += line("historyReplyCancelFgOver", t.onSurface);

	// Message bubbles (M3 tonal containers)
	p += line("msgInBg", t.surfaceContainer);
	p += line("msgInBgSelected", t.surfaceContainerHighest);
	p += line("msgOutBg", t.primaryContainer);
	p += line("msgOutBgSelected", t.secondaryContainer);
	p += line("historyTextInFg", t.onSurface);
	p += line("historyTextInFgSelected", t.onSurface);
	p += line("historyTextOutFg", t.onPrimaryContainer);
	p += line("historyTextOutFgSelected", t.onPrimaryContainer);
	p += line("msgInDateFg", t.onSurfaceVariant);
	p += line("msgInDateFgSelected", t.onSurface);
	p += line("msgOutDateFg", t.onPrimaryContainer);
	p += line("msgOutDateFgSelected", t.onPrimaryContainer);
	p += line("msgInServiceFg", t.primary);
	p += line("msgInServiceFgSelected", t.primary);
	p += line("msgOutServiceFg", t.primary);
	p += line("msgOutServiceFgSelected", t.primary);
	p += line("msgInReplyBarColor", t.primary);
	p += line("msgOutReplyBarColor", t.primary);
	p += line("historyLinkInFg", t.primary);
	p += line("historyLinkOutFg", t.primary);

	// Buttons & inputs
	p += line("activeButtonBg", t.primary);
	p += line("activeButtonBgOver", t.onPrimaryContainer);
	p += line("activeButtonBgRipple", t.primaryContainer);
	p += line("activeButtonFg", t.onPrimary);
	p += line("activeButtonFgOver", t.onPrimary);
	p += line("lightButtonBg", t.surface);
	p += line("lightButtonBgOver", t.surfaceContainerHigh);
	p += line("lightButtonBgRipple", t.surfaceContainerHighest);
	p += line("lightButtonFg", t.primary);
	p += line("lightButtonFgOver", t.primary);
	p += line("boxBg", t.surfaceContainerLow);
	p += line("boxTitleFg", t.onSurface);
	p += line("boxTextFg", t.onSurface);
	p += line("boxTextFgError", t.error);
	p += line("sideBarBg", t.surface);
	p += line("sideBarBgActive", t.secondaryContainer);
	p += line("sideBarTextFg", t.onSurfaceVariant);
	p += line("sideBarTextFgActive", t.onPrimaryContainer);
	p += line("sideBarIconFg", t.onSurfaceVariant);
	p += line("sideBarIconFgActive", t.onPrimaryContainer);

	return p;
}

bool ApplyMaterialYou3Theme(int preset) {
	const auto bytes = BuildMaterialYou3Palette(preset);
	if (!Window::Theme::ApplyEditedPalette(bytes)) {
		return false;
	}
	Window::Theme::KeepApplied();
	return true;
}

} // namespace FavoriteGram

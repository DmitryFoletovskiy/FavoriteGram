/*
This file is part of FavoriteGram, a custom fork of Telegram Desktop.
*/
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>

namespace FavoriteGram {

// 0 = Lavender (M3 Baseline), 1 = Teal, 2 = Rose, 3 = Sage
[[nodiscard]] QString MaterialYou3PresetName(int preset);
[[nodiscard]] QByteArray BuildMaterialYou3Palette(int preset);
bool ApplyMaterialYou3Theme(int preset);

} // namespace FavoriteGram


#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <string>

using namespace geode::prelude;

// Ruta del archivo calculada una sola vez
const std::filesystem::path& getOverlayPath() {

    static const auto path = []() -> std::filesystem::path {

        wchar_t* home = nullptr;
        size_t length = 0;

        if (_wdupenv_s(&home, &length, L"USERPROFILE") != 0 || !home) {
            return {};
        }

        auto result =
            std::filesystem::path(home) / "GDLiveOverlay.txt";

        std::free(home);

        return result;

    }();

    return path;
}

// Detección de dificultad
const char* getDifficulty(GJGameLevel* level) {

    // Niveles oficiales de RobTop
    if (level->m_levelType == GJLevelType::Main) {

        switch (level->m_levelID.value()) {
            case 1: return "Easy";
            case 2: return "Easy";
            case 3: return "Normal";
            case 4: return "Normal";
            case 5: return "Hard";
            case 6: return "Hard";
            case 7: return "Harder";
            case 8: return "Harder";
            case 9: return "Harder";
            case 10: return "Insane";
            case 11: return "Insane";
            case 12: return "Insane";
            case 13: return "Insane";
            case 14: return "Hard Demon";
            case 15: return "Insane";
            case 16: return "Insane";
            case 17: return "Harder";
            case 18: return "Hard Demon";
            case 19: return "Harder";
            case 20: return "Hard Demon";
            case 21: return "Insane";
            case 22: return "Insane";
        }
    }

    // Niveles Demon online
    if (level->m_demon.value()) {

        switch (level->m_demonDifficulty) {
            case 3: return "Easy Demon";
            case 4: return "Medium Demon";
            case 5: return "Insane Demon";
            case 6: return "Extreme Demon";
            default: return "Hard Demon";
        }
    }

    // Niveles Auto
    if (level->m_autoLevel)
        return "Auto";

    // Niveles sin calificar
    if (level->m_ratingsSum == 0)
        return "Unrated";

    // Dificultades normales online
    switch (level->m_ratingsSum / 10) {
        case 1: return "Easy";
        case 2: return "Normal";
        case 3: return "Hard";
        case 4: return "Harder";
        case 5: return "Insane";
        default: return "Unknown";
    }
}

class $modify(GDLiveOverlay, PlayLayer) {

    bool init(GJGameLevel* level, bool dontCreateObjects) {

        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        const auto& path = getOverlayPath();

        if (path.empty() || !level)
            return true;

        // Información anterior almacenada en memoria
        static std::string lastData;

        std::string data;

        data.reserve(256);

        // Nombre
        data += level->m_levelName.c_str();
        data += '\n';

        // Dificultad
        data += getDifficulty(level);
        data += '\n';

        // ID
        data += "ID: ";
        data += std::to_string(level->m_levelID.value());
        data += '\n';

        // Creador
        data += "By: ";

        if (level->m_levelType == GJLevelType::Main) {
            data += "RobTop";
        } else {
            data += level->m_creatorName.c_str();
        }

        data += '\n';

        // Evitar escrituras innecesarias
        if (data == lastData) {

            std::error_code error;

            if (std::filesystem::exists(path, error) && !error)
                return true;
        }

        // Escribir únicamente cuando cambien los datos
        std::ofstream file(
            path,
            std::ios::binary | std::ios::trunc
        );

        if (file.is_open()) {

            file.write(
                data.data(),
                static_cast<std::streamsize>(data.size())
            );

            file.close();

            if (file) {
                lastData = std::move(data);
            }
        }

        return true;
    }
};

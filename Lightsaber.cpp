#include "Lightsaber.h"

Q_INVOKABLE void loadCrystalData() {
    std::ifstream crystal_file("KotorLightsaberApp/data/crystals.json");
    crystals_json = json::parse(crystal_file);
    crystal_file.close();
    if(crystals_json.size() == NULL) {
        qInfo() << "Data failed to load\n";
        return;
    }
    return;
}

Q_INVOKABLE std::string updateDisplayText() {
    std::string return_string;


    return return_string;
};
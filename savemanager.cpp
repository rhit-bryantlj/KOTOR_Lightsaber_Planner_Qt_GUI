#include "savemanager.h"

/*
uint _64 = [dead space=7][L2 up 2 = 4][L2 up 1 = 4][L2 color = 3][L2 saber type=2][L2 flag=1]
                [L1 up 2=4][L1 up 1=4][L1 color=3][saber typ=2][char=5][wis=5][int=5][dex=5][con=5][str=5]
*/

void SaveManager::saveConfig(const QString &saveName, bool second_equipped){
    qInfo() << "Saving Config";
    uint64_t build = 0;

    //if second saber equipped, put in at the front end of
    // the build num in same order with a flag to check
    // first in the loading function
    if(second_equipped){ // check Lightsaber ls saber type for if type == dual
        build += m_ls->upcrys2S2();
        build = build << 4;
        build += m_ls->upcrys1S2();
        build = build << 3;
        build += m_ls->colorcrysS2();
        build = build << 2;
        build += m_ls->sabertypeS2();
        build = build << 1;
        build += 1; // flag 1 to indicate that there is a second saber to load
        build = build << 4;
    }

    std::array<int,6> attr = m_ls->attributes();

    // 5 = charisma
    build = build << 5;
    build += attr[5];

    // 4 = wis
    build = build << 5;
    build += attr[4];

    // 3 = int
    build = build << 5;
    build += attr[3];

    // 2 = con
    build = build << 5;
    build += attr[2];

    // 1 = dex
    build = build << 5;
    build += attr[1];

    // 0 = str
    build = build << 5;
    build += attr[0];

    // qInfo() << build;
    std::ifstream save_file("KotorLightsaberApp/data/saves.json");
    if(!save_file.is_open()){
        qInfo() << "did not open";
        return;
    }

    json saves_json = json::parse(save_file);
    save_file.close();

    saves_json[saveName.toStdString()] = build;

    std::ofstream save_write("KotorLightsaberApp/data/saves.json");
    if(!save_write.is_open()){
        qInfo() << "did not open to write";
        return;
    }
    save_write << saves_json.dump(1);
    save_write.close();
}

void SaveManager::loadConfig(const QString &select_build){
    std::ifstream save_file("KotorLightsaberApp/data/saves.json");
    json saves_json = json::parse(save_file);
    save_file.close();
    if(saves_json.size() == NULL) {
        qInfo() << "No current saves available.\n";
        return;
    }

    //have app load the saves, open a popup, user select name from the list
    uint64_t build = saves_json[select_build.toStdString()];

    m_ls->setStr(STR_MASK & build);
    m_ls->setDex((DEX_MASk & build) >> 5);
    m_ls->setCon((CON_MASK & build) >> 10);
    m_ls->setInt((INT_MASK & build) >> 15);
    m_ls->setWis((WIS_MASK & build) >> 20);
    m_ls->setChar((CHAR_MASK & build) >> 25);

    m_ls->setSaber((S1_TYPE_MASK & build) >> 30);
    m_ls->setColor((S1_COLOR_MASK & build) >> 32);
    m_ls->setUpgrade1((S1_CRYSTAL_1_MASK & build) >> 35);
    m_ls->setUpgrade2((S1_CRYSTAL_2_MASK & build) >> 39);

    if((S2_FLAG & build) >> 43){
        // second_equipped = true; return this flag to the main.qml
        m_ls->setSaber2((S2_TYPE_MASK & build) >> 44);
        m_ls->setColor2((S2_COLOR_MASK & build) >> 46);
        m_ls->setS2Upgrade1((S2_CRYSTAL_1_MASK & build) >> 49);
        m_ls->setS2Upgrade2((S2_CRYSTAL_2_MASK & build) >> 53);
    } else{
        // second_equipped = false;
    }
}

// somehow pull the saves and return a string to display in a popup
std::vector<std::string> SaveManager::getSaves(){
    std::vector<std::string> savelist;
    std::ifstream save_file("KotorLightsaberApp/data/saves.json");
    if(!save_file.is_open()){
        qInfo() << "did not open";
        return {};
    }

    json saves_json = json::parse(save_file);

    if(saves_json.size() == NULL) {
        qInfo() << "currently no saves";
        return {};
    }

    for (auto item = saves_json.begin(); item != saves_json.end(); item++){
        savelist.push_back(item.key());
        qInfo() << item.key();
    }

    qInfo() << savelist;
    return savelist;
}

void SaveManager::deleteSave(const QString &saveName){
    std::ifstream save_file("KotorLightsaberApp/data/saves.json");
    json saves_json = json::parse(save_file);
    save_file.close();
    if(saves_json.size() == NULL) {
        qInfo() << "No current saves available.\n";
        return;
    }

    // user will have already selected save to delete by the popup showing current saves
    saves_json.erase(saveName.toStdString());
    std::ofstream save_write("KotorLightsaberApp/data/saves.json");
    if(!save_write.is_open()){
        qInfo() << "did not open to write";
        return;
    }
    save_write << saves_json.dump(1);
    save_write.close();
}
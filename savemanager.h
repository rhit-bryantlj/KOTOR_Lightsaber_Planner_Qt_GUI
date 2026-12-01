#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <QObject>
#include <QString>
#include <QDebug>
#include <fstream>
#include <vector>

#include "Lightsaber.h"
#include"nlohmann/json.hpp"

using json = nlohmann::json;

const uint64_t STR_MASK = 0x1F;
const uint64_t DEX_MASk = 0x3E0;
const uint64_t CON_MASK = 0x7C00;
const uint64_t INT_MASK = 0xF8000;
const uint64_t WIS_MASK = 0x1F00000;
const uint64_t CHAR_MASK = 0x3E000000;
const uint64_t S1_TYPE_MASK = 0xC0000000;
const uint64_t S1_COLOR_MASK = 0x700000000;
const uint64_t S1_CRYSTAL_1_MASK = 0x7800000000;
const uint64_t S1_CRYSTAL_2_MASK = 0x78000000000;
const uint64_t S2_FLAG = 0x80000000000;
const uint64_t S2_TYPE_MASK = 0x300000000000;
const uint64_t S2_COLOR_MASK = 0x1C00000000000;
const uint64_t S2_CRYSTAL_1_MASK = 0x1E000000000000;
const uint64_t S2_CRYSTAL_2_MASK = 0x1E0000000000000;

class SaveManager : public QObject
{
    Q_OBJECT
public:
    SaveManager(Lightsaber *ls, QObject *parent = nullptr)
        : QObject(parent), m_ls(ls) {save_names = getSaves();}

    Q_INVOKABLE void saveConfig(const QString &saveName, bool second_equipped);
    Q_INVOKABLE void loadConfig(const QString &select_build);
    Q_INVOKABLE std::vector<std::string> getSaves();
    Q_INVOKABLE void deleteSave(const QString &saveName);
signals:

private:
    Lightsaber *m_ls;
    std::vector<std::string> save_names;
};

#endif // SAVEMANAGER_H

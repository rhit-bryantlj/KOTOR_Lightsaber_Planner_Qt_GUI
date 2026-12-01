#ifndef LIGHTSABER_H
#define LIGHTSABER_H

#include <QObject>
#include <QDebug>
#include <fstream>

#include<array>
#include"nlohmann/json.hpp"

using json = nlohmann::json;
json crystals_json;

class Lightsaber : public QObject
{
    Q_OBJECT

public:
    Q_INVOKABLE std::array<int,6> attributes() const {return m_attributes;}
    Q_INVOKABLE int sabertype() const {return m_sabertype;}
    Q_INVOKABLE int colorcrys() const {return m_colorcrys;}
    Q_INVOKABLE int upcrys1() const {return m_upcrys1;}
    Q_INVOKABLE int upcrys2() const {return m_upcrys2;}

    Q_INVOKABLE void setStr(int t) {m_attributes[0] = t;}
    Q_INVOKABLE void setCon(int t) {m_attributes[1] = t;}
    Q_INVOKABLE void setDex(int t) {m_attributes[2] = t;}
    Q_INVOKABLE void setInt(int t) {m_attributes[3] = t;}
    Q_INVOKABLE void setWis(int t) {m_attributes[4] = t;}
    Q_INVOKABLE void setChar(int t) {m_attributes[5] = t;}
    Q_INVOKABLE void setSaber(int t) {m_sabertype = t;}
    Q_INVOKABLE void setColor(int t) {m_colorcrys = t;}
    Q_INVOKABLE void setUpgrade1(int t) {m_upcrys1 = t;}
    Q_INVOKABLE void setUpgrade2(int t) {m_upcrys2 = t;}

    Q_INVOKABLE int sabertypeS2() const {return m_saber2type;}
    Q_INVOKABLE int colorcrysS2() const {return m_colorcrys2;}
    Q_INVOKABLE int upcrys1S2() const {return m_saber2up1;}
    Q_INVOKABLE int upcrys2S2() const {return m_saber2up2;}
    Q_INVOKABLE void setSaber2(int t) {m_saber2type = t;}
    Q_INVOKABLE void setColor2(int t) {m_colorcrys2 = t;}
    Q_INVOKABLE void setS2Upgrade1(int t) {m_saber2up1 = t;}
    Q_INVOKABLE void setS2Upgrade2(int t) {m_saber2up2 = t;}

    Q_INVOKABLE std::string updateDisplayText();

private:
    std::array<int,6> m_attributes = {8,8,8,8,8,8};
    int m_sabertype;
    int m_colorcrys;
    int m_upcrys1;
    int m_upcrys2;

    int m_saber2type;
    int m_colorcrys2;
    int m_saber2up1;
    int m_saber2up2;
};

#endif // LIGHTSABER_H

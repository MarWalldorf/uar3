#pragma once
#include "FeedbackLoop.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <vector>
#include <QTimer>
#include <array>

enum class SimRole { Stationary, Regulator, Object };

class MenagerSymulacji : public QObject
{
    Q_OBJECT
    FeedbackLoop loop;
    QTimer* timer;
    int timerInteval = 200;

    SimRole currentRole = SimRole::Stationary;
    bool useGenState = false;
    double currentWz = 0.0;

    double last_y = 0.0;
    double current_wz = 0.0;
    double current_u = 0.0;
    double current_e = 0.0;

public:
    MenagerSymulacji(FeedbackLoop loop, QObject* parent = nullptr);
    ~MenagerSymulacji();

    // Parametry ARX
    void SetAParams(std::vector<double> a_);
    void SetBParams(std::vector<double> b_);
    void SetK(int k_);
    void SetZ(double z_);
    void SetULimits(bool state, double min_, double max_);
    void SetYLimits(bool state, double min_, double max_);
    void ARX_Clear();
    void Reset_Regulator();
    ARX_Model& GetARX();

    // Parametry PID
    void SetKp(double Kp_);
    void SetTi(double Ti_);
    void SetTd(double Td_);
    void SetIType(bool I_type_);
    void ClearIntegral();
    void Clear_Derivative();
    double getKp();
    double getTi();
    double getTd();
    bool getIType(); // Nowy getter

    // Parametry Generatora
    void SetGeneratorType(bool type_);
    void SetGeneratorParameters(int T_);
    void SetGeneratorAmplitude(double A_);
    void SetGeneratorShift(double S_);
    void SetGeneratorPulseWidth(double p_);
    void ResetGeneratorCounter();
    void setUseGen(bool);
    void setWZadane(double wz);
    void setGraphTime(double time);

    // Nowe gettery do synchronizacji UI
    double getAmplitude();
    double getShift();
    double getPulseWidth();
    int getPeriod();
    double getWz();
    bool getUseGen();
    bool getGenType();
    double getGraphTime();


    // Symulacja
    std::array<double,7> Symuluj();
    void ChangeRunningState();
    bool GetRunningState();
    void setInterval(int);
    void setTimerState(bool);
    int getInterval();

    QJsonDocument Serialize();
    void deserialize(QJsonDocument doc);
    void Reset();

    // Sieć
    void setRole(SimRole role);
    SimRole getRole();
    void ReceiveNetworkY(double y);

    // ZMODYFIKOWANE: Zastąpiono "double CalculateARX_Only(double u);" nową wersją:
    double CalculateARX_Network(double u, double wz);

private slots:
    void TriggerSim();
private:
    double graphTime = 10.0;

signals:
    void UpdateSim(std::array<double,7>);
    void SendNetworkU(double u, double wz);
};

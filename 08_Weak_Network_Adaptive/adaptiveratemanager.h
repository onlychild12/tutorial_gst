#ifndef ADAPTIVERATEMANAGER_H
#define ADAPTIVERATEMANAGER_H

#include <QObject>
#include <QTimer>
#include <gst/gst.h>

struct BitrateProfile {
    QString name;
    QString url;
    int bitrate;  // bps
    int width;
    int height;
};

class AdaptiveRateManager : public QObject
{
    Q_OBJECT
public:
    explicit AdaptiveRateManager(QObject *parent = nullptr);
    ~AdaptiveRateManager();

    void addProfile(const BitrateProfile &profile);
    void setCurrentProfile(const QString &profileName);

    void startMonitoring();
    void stopMonitoring();

    // 网络统计
    void updateBandwidth(double mbps);
    void updateLossRate(double percent);

signals:
    void profileChanged(const QString &newProfile, int bitrate);
    void networkQualityChanged(const QString &quality);  // "good", "fair", "poor"
    void switchingProfile(const QString &from, const QString &to);

private:
    QList<BitrateProfile> m_profiles;
    QString m_currentProfile;
    QTimer *m_monitorTimer = nullptr;

    // 网络状态
    double m_bandwidth = 0.0;      // Mbps
    double m_lossRate = 0.0;       // %
    double m_jitter = 0.0;         // ms

    // 切换控制
    int m_switchCount = 0;
    QTimer *m_hysteresisTimer = nullptr;
    bool m_inTransition = false;

    QString selectBestProfile() const;
    void performSwitch(const QString &targetProfile);
};

#endif // ADAPTIVERATEMANAGER_H

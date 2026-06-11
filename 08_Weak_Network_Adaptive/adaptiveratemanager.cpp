#include "adaptiveratemanager.h"
#include <QDebug>
#include <algorithm>

AdaptiveRateManager::AdaptiveRateManager(QObject *parent) : QObject(parent)
{
    m_monitorTimer = new QTimer(this);
    m_monitorTimer->setInterval(2000);  // 2秒评估一次
    connect(m_monitorTimer, &QTimer::timeout, [this]() {
        if (m_inTransition) return;
        QString best = selectBestProfile();
        if (!best.isEmpty() && best != m_currentProfile) {
            performSwitch(best);
        }
    });

    m_hysteresisTimer = new QTimer(this);
    m_hysteresisTimer->setSingleShot(true);
    m_hysteresisTimer->setInterval(5000);  // 5秒防抖动
    connect(m_hysteresisTimer, &QTimer::timeout, [this]() {
        m_inTransition = false;
    });
}

AdaptiveRateManager::~AdaptiveRateManager() = default;

void AdaptiveRateManager::addProfile(const BitrateProfile &profile)
{
    m_profiles.append(profile);
    // 按码率排序
    std::sort(m_profiles.begin(), m_profiles.end(),
        [](const BitrateProfile &a, const BitrateProfile &b) {
            return a.bitrate < b.bitrate;
        });
}

void AdaptiveRateManager::setCurrentProfile(const QString &profileName)
{
    m_currentProfile = profileName;
}

void AdaptiveRateManager::startMonitoring()
{
    m_monitorTimer->start();
}

void AdaptiveRateManager::stopMonitoring()
{
    m_monitorTimer->stop();
}

void AdaptiveRateManager::updateBandwidth(double mbps)
{
    m_bandwidth = mbps;
}

void AdaptiveRateManager::updateLossRate(double percent)
{
    m_lossRate = percent;
}

QString AdaptiveRateManager::selectBestProfile() const
{
    if (m_profiles.isEmpty()) return QString();

    // 评估网络质量
    QString quality = "good";
    if (m_lossRate > 5.0 || m_bandwidth < 1.0) {
        quality = "poor";
    } else if (m_lossRate > 2.0 || m_bandwidth < 3.0) {
        quality = "fair";
    }
    emit networkQualityChanged(quality);

    // 根据网络质量选择码率
    double targetBitrate = 0;
    if (quality == "poor") {
        targetBitrate = qMin(500.0, m_bandwidth * 0.5);  // 低码率，保守估计
    } else if (quality == "fair") {
        targetBitrate = qMin(1500.0, m_bandwidth * 0.7);
    } else {
        targetBitrate = m_bandwidth * 0.8;  // 高码率
    }

    // 找到最接近的 profile
    QString bestProfile;
    int bestBitrate = 0;
    for (const auto &p : m_profiles) {
        if (p.bitrate <= targetBitrate * 1000 && p.bitrate > bestBitrate) {
            bestProfile = p.name;
            bestBitrate = p.bitrate;
        }
    }

    return bestProfile;
}

void AdaptiveRateManager::performSwitch(const QString &targetProfile)
{
    if (m_inTransition) return;

    m_inTransition = true;
    m_hysteresisTimer->start();

    QString oldProfile = m_currentProfile;
    m_currentProfile = targetProfile;

    emit switchingProfile(oldProfile, targetProfile);

    // 通知外部切换
    auto it = std::find_if(m_profiles.begin(), m_profiles.end(),
        [&targetProfile](const BitrateProfile &p) { return p.name == targetProfile; });
    if (it != m_profiles.end()) {
        emit profileChanged(targetProfile, it->bitrate);
    }
}

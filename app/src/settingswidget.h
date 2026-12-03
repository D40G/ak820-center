/*
 * settingswidget.h — connection, auto-sleep, clock sync, battery.
 */
#pragma once

#include "device.h"
#include <QWidget>
#include <QComboBox>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>

namespace ak820 {

class SettingsWidget : public QWidget {
    Q_OBJECT
public:
    explicit SettingsWidget(QWidget *parent = nullptr);

private slots:
    void refreshConnection();
    void applySleep();
    void syncClockNow();
    void pollBattery();

private:
    QComboBox *m_sleep = nullptr;
    QComboBox *m_fn = nullptr;
    QComboBox *m_response = nullptr;
    QCheckBox *m_altTab = nullptr;
    QCheckBox *m_altF4 = nullptr;
    QCheckBox *m_win = nullptr;
    QPushButton *m_sleepBtn = nullptr;
    QPushButton *m_clockBtn = nullptr;
    QLabel *m_batt = nullptr;
    QLabel *m_conn = nullptr;
    QLabel *m_status = nullptr;
};

} /* namespace ak820 */

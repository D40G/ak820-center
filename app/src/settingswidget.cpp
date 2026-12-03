#include "settingswidget.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSettings>
#include <QMessageBox>

namespace ak820 {

SettingsWidget::SettingsWidget(QWidget *parent) : QWidget(parent) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(10);

    auto *connBox = new QGroupBox("Connection");
    m_conn = new QLabel("Not connected");
    m_conn->setObjectName("hint");
    auto *connLay = new QVBoxLayout(connBox);
    connLay->addWidget(m_conn);
    auto *usbOnly = new QLabel("This app configures the keyboard over wired USB only. "
                               "The 2.4G dongle and Bluetooth are not supported.");
    usbOnly->setObjectName("hint");
    usbOnly->setWordWrap(true);
    connLay->addWidget(usbOnly);
    root->addWidget(connBox);

    auto *powerBox = new QGroupBox("Keyboard settings (wired USB)");
    auto *power = new QFormLayout(powerBox);
    power->setSpacing(10);
    m_sleep = new QComboBox;
    m_sleep->addItem("Never", 0);
    m_sleep->addItem("1 minute", 1);
    m_sleep->addItem("5 minutes", 2);
    m_sleep->addItem("30 minutes", 3);
    m_fn = new QComboBox;
    m_fn->addItem("Momentary (code 0)", 0);
    m_fn->addItem("Toggle (code 1)", 1);
    m_response = new QComboBox;
    m_response->addItem("Raw code 0 (mapping unverified)", 0);
    m_response->addItem("2-3 ms", 1);
    m_response->addItem("5-6 ms", 2);
    m_response->addItem("8-9 ms", 3);
    m_response->addItem("13-14 ms", 4);
    m_response->addItem("17-18 ms", 5);
    m_response->setToolTip("Approximate wired response times; wireless latency differs. Firmware codes unchanged.");
    m_altTab = new QCheckBox("Disable Alt+Tab");
    m_altF4 = new QCheckBox("Disable Alt+F4");
    m_win = new QCheckBox("Disable Windows / Super key");
    QSettings saved;
    auto select = [&saved](QComboBox *box, const char *key, int fallback) {
        const int idx = box->findData(saved.value(key, fallback).toInt());
        box->setCurrentIndex(idx >= 0 ? idx : box->findData(fallback));
    };
    select(m_sleep, "keyboardSettings/sleep", 3);
    select(m_fn, "keyboardSettings/fn", 0);
    select(m_response, "keyboardSettings/response", 1);
    m_altTab->setChecked(saved.value("keyboardSettings/altTab", false).toBool());
    m_altF4->setChecked(saved.value("keyboardSettings/altF4", false).toBool());
    m_win->setChecked(saved.value("keyboardSettings/win", false).toBool());
    m_sleepBtn = new QPushButton("Apply all keyboard settings (experimental)");
    auto *sleepWarning = new QLabel("All six settings are written together. Values are local preferences, not read from the keyboard. The standby fix was hardware-tested; the new fields and level mappings still need physical testing.");
    sleepWarning->setWordWrap(true);
    power->addRow(sleepWarning);
    power->addRow("Sleep after", m_sleep);
    power->addRow("Fn switch", m_fn);
    power->addRow("Key response time", m_response);
    power->addRow(m_altTab);
    power->addRow(m_altF4);
    power->addRow(m_win);
    power->addRow(QString(), m_sleepBtn);
    root->addWidget(powerBox);

    auto *screenBox = new QGroupBox("Mini screen / clock");
    auto *scr = new QVBoxLayout(screenBox);
    scr->setSpacing(10);
    m_clockBtn = new QPushButton("Sync keyboard clock");
    m_clockBtn->setObjectName("accent");
    m_batt = new QLabel("Battery: —");
    scr->addWidget(m_clockBtn);
    scr->addWidget(m_batt);
    auto *batteryRefresh = new QPushButton("Refresh battery");
    scr->addWidget(batteryRefresh);
    root->addWidget(screenBox);

    m_status = new QLabel;
    root->addWidget(m_status);
    root->addStretch(1);

    connect(m_sleepBtn, &QPushButton::clicked, this, &SettingsWidget::applySleep);
    connect(m_clockBtn, &QPushButton::clicked, this, &SettingsWidget::syncClockNow);
    connect(batteryRefresh, &QPushButton::clicked, this, &SettingsWidget::pollBattery);
    refreshConnection();
    pollBattery();
}

void SettingsWidget::refreshConnection() {
    Device *d = Device::instance();
    if (d->isConnected())
        m_conn->setText(QString("Connected: %1").arg(d->devicePath()));
    else if (d->connectKeyboard())
        m_conn->setText(QString("Connected: %1").arg(d->devicePath()));
    else
        m_conn->setText(QString("Not connected — %1").arg(d->lastError()));
}

void SettingsWidget::applySleep() {
    const ak820_settings settings = {
        m_altTab->isChecked(), m_altF4->isChecked(), m_win->isChecked(),
        m_fn->currentData().toInt(), m_sleep->currentData().toInt(),
        m_response->currentData().toInt()
    };
    if (QMessageBox::question(this, "Write keyboard settings",
            "This writes all six settings together, not just standby. "
            "The keyboard cannot yet be read back. Apply these values?") != QMessageBox::Yes)
        return;
    if (Device::instance()->setKeyboardSettings(settings)) {
        QSettings saved;
        saved.setValue("keyboardSettings/sleep", settings.sleep);
        saved.setValue("keyboardSettings/fn", settings.fn_switch);
        saved.setValue("keyboardSettings/response", settings.response);
        saved.setValue("keyboardSettings/altTab", bool(settings.disable_alt_tab));
        saved.setValue("keyboardSettings/altF4", bool(settings.disable_alt_f4));
        saved.setValue("keyboardSettings/win", bool(settings.disable_win));
        saved.sync();
        m_status->setText("Settings acknowledged; device readback unavailable.");
        m_status->setStyleSheet("color:#7ec97e;");
    } else {
        m_status->setText(QString("Error: %1").arg(Device::instance()->lastError()));
        m_status->setStyleSheet("color:#e07070;");
    }
}

void SettingsWidget::syncClockNow() {
    if (Device::instance()->syncClock())
        m_status->setText("Clock synchronized.");
    else
        m_status->setText(QString("Error: %1").arg(Device::instance()->lastError()));
    m_status->setStyleSheet(m_status->text().startsWith("Clock")
                                ? "color:#7ec97e;" : "color:#e07070;");
}

void SettingsWidget::pollBattery() {
    Device *d = Device::instance();
    BatteryStatus st = d->battery();
    if (st.valid)
        m_batt->setText(st.wiredFull
                            ? "Battery: wired (full)"
                            : QString("Battery: %1 %").arg(st.percent));
    else
        m_batt->setText("Battery: —");
    refreshConnection();
}

} /* namespace ak820 */

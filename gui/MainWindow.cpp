#include "MainWindow.hpp"
#include "StyleSheet.hpp"
#include <QApplication>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QProgressBar>
#include <QTableWidget>
#include <QTimer>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QColor>
namespace
{
    QFrame *card()
    {
        auto *f = new QFrame;
        f->setObjectName("card");
        f->setMinimumHeight(105);
        return f;
    }
    QVBoxLayout *verticalCardLayout(QFrame *frame)
    {
        auto *layout = new QVBoxLayout(frame);
        layout->setContentsMargins(16, 13, 16, 13);
        return layout;
    }
    QLabel *makeLabel(const QString &s, const char *id = nullptr)
    {
        auto *l = new QLabel(s);
        if (id)
            l->setObjectName(id);
        return l;
    }
    QTableWidget *table(QStringList h)
    {
        auto *t = new QTableWidget(0, h.size());
        t->setHorizontalHeaderLabels(h);
        t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        t->verticalHeader()->hide();
        t->setAlternatingRowColors(true);
        t->setEditTriggers(QAbstractItemView::NoEditTriggers);
        return t;
    }
}
MainWindow::MainWindow(QWidget *p) : QMainWindow(p), engine_(std::make_unique<biosec::BioSecDhcpEngine>())
{
    setWindowTitle("BioSec-LAN | DHCP Immune System");
    resize(1240, 820);
    setStyleSheet(BioSecStyle::qss);
    auto *root = new QWidget;
    setCentralWidget(root);
    auto *outer = new QVBoxLayout(root);
    outer->setContentsMargins(24, 20, 24, 20);
    outer->setSpacing(15);
    auto *head = new QHBoxLayout;
    auto *brand = new QVBoxLayout;
    brand->addWidget(makeLabel("BIOSEC-LAN  /  DHCP IMMUNE SYSTEM", "title"));
    brand->addWidget(makeLabel("OFFLINE SIMULATION  |  PROGRAMMING FOR CS", "muted"));
    head->addLayout(brand);
    head->addStretch();
    auto *live = makeLabel("● SIMULATION ONLINE");
    live->setStyleSheet("color:#56e0c2;font-weight:700");
    head->addWidget(live);
    outer->addLayout(head);
    auto *metrics = new QGridLayout;
    auto *c1 = card();
    auto *c1Layout = verticalCardLayout(c1);
    processed_ = makeLabel("0", "metric");
    c1Layout->addWidget(makeLabel("PACKETS PROCESSED", "muted"));
    c1Layout->addWidget(processed_);
    metrics->addWidget(c1, 0, 0);
    auto *c2 = card();
    auto *c2Layout = verticalCardLayout(c2);
    blocked_ = makeLabel("0", "metric");
    blocked_->setStyleSheet("color:#ff758f;font-size:24pt;font-weight:700");
    c2Layout->addWidget(makeLabel("THREATS BLOCKED", "muted"));
    c2Layout->addWidget(blocked_);
    metrics->addWidget(c2, 0, 1);
    auto *c3 = card();
    auto *c3Layout = verticalCardLayout(c3);
    pool_ = makeLabel("10 / 10", "metric");
    c3Layout->addWidget(makeLabel("DHCP POOL AVAILABLE", "muted"));
    c3Layout->addWidget(pool_);
    metrics->addWidget(c3, 0, 2);
    auto *c4 = card();
    auto *c4Layout = verticalCardLayout(c4);
    health_ = makeLabel("NOMINAL", "metric");
    c4Layout->addWidget(makeLabel("IMMUNE POSTURE", "muted"));
    c4Layout->addWidget(health_);
    metrics->addWidget(c4, 0, 3);
    outer->addLayout(metrics);
    auto *sim = card();
    auto *sl = new QHBoxLayout(sim);
    sl->setContentsMargins(16, 13, 16, 13);
    sl->addWidget(makeLabel("SIMULATE PACKET", "muted"));
    message_ = new QComboBox;
    for (auto x : {"DISCOVER", "OFFER", "REQUEST", "ACK", "NAK", "RELEASE"})
        message_->addItem(x);
    sl->addWidget(message_);
    mac_ = new QLineEdit("02:00:00:00:00:10");
    mac_->setPlaceholderText("Client MAC");
    sl->addWidget(mac_);
    auto *send = new QPushButton("Inject Packet");
    send->setObjectName("primary");
    sl->addWidget(send);
    sl->addSpacing(16);
    sl->addWidget(makeLabel("SCENARIO", "muted"));
    scenario_ = new QComboBox;
    for (auto x : {"Normal DHCP handshake", "DHCP starvation burst", "Frame/payload MAC spoofing", "Gateway preservation", "Lease release and reuse", "Unknown client admission", "Replay resistance"})
        scenario_->addItem(x);
    sl->addWidget(scenario_, 1);
    auto *run = new QPushButton("Run Scenario");
    sl->addWidget(run);
    auto *all = new QPushButton("Run All · 7");
    sl->addWidget(all);
    auto *reset = new QPushButton("Reset");
    sl->addWidget(reset);
    demoControl_ = new QPushButton("Pause Demo");
    sl->addWidget(demoControl_);
    outer->addWidget(sim);
    auto *tabs = new QTabWidget;
    auto *overview = new QWidget;
    auto *ov = new QGridLayout(overview);
    auto *logCard = card();
    auto *ll = verticalCardLayout(logCard);
    ll->addWidget(makeLabel("DHCP EVENT STREAM", "muted"));
    log_ = new QListWidget;
    ll->addWidget(log_);
    ov->addWidget(logCard, 0, 0, 2, 1);
    auto *leaseCard = card();
    auto *vl = verticalCardLayout(leaseCard);
    vl->addWidget(makeLabel("ACTIVE DHCP LEASES", "muted"));
    leases_ = table({"CLIENT MAC", "LEASED IP", "STATE"});
    vl->addWidget(leases_);
    ov->addWidget(leaseCard, 0, 1);
    auto *deviceCard = card();
    auto *dl = verticalCardLayout(deviceCard);
    dl->addWidget(makeLabel("IMMUNE SELF-CELL REGISTRY", "muted"));
    devices_ = table({"DEVICE", "MAC ADDRESS", "TRUST"});
    dl->addWidget(devices_);
    ov->addWidget(deviceCard, 1, 1);
    tabs->addTab(overview, "Operations");
    auto *def = new QWidget;
    auto *dv = new QVBoxLayout(def);
    dv->addWidget(makeLabel("POOL PRESSURE", "muted"));
    usage_ = new QProgressBar;
    usage_->setRange(0, 10);
    usage_->setValue(0);
    usage_->setFormat("%v addresses allocated / 10");
    dv->addWidget(usage_);
    auto *info = makeLabel("Defense pipeline: MAC identity validation → sliding-window throttle → transaction replay memory → anomaly scoring → DHCP lease policy. All events are generated locally; no NIC access or network traffic is used.");
    info->setWordWrap(true);
    info->setObjectName("muted");
    dv->addWidget(info);
    dv->addStretch();
    tabs->addTab(def, "Defense Model");
    outer->addWidget(tabs, 1);
    connect(send, &QPushButton::clicked, this, &MainWindow::sendPacket);
    connect(run, &QPushButton::clicked, this, &MainWindow::runScenario);
    connect(all, &QPushButton::clicked, this, &MainWindow::runAll);
    connect(reset, &QPushButton::clicked, this, &MainWindow::resetEngine);
    demoTimer_ = new QTimer(this);
    connect(demoTimer_, &QTimer::timeout, this, [this]()
            {const std::string client="02:00:00:00:00:03";if(demoStep_%7==6)engine_->simulate(biosec::MsgType::Discover,"02:AA:BB:CC:DD:01","02:AA:BB:CC:DD:FF");else if(demoStep_%3==0)engine_->simulate(biosec::MsgType::Discover,client);else if(demoStep_%3==1)engine_->simulate(biosec::MsgType::Request,client);else engine_->simulate(biosec::MsgType::Release,client);++demoStep_;refresh(); });
    connect(demoControl_, &QPushButton::clicked, this, [this]()
            {if(demoTimer_->isActive()){demoTimer_->stop();demoControl_->setText("Resume Demo");}else{demoTimer_->start(1300);demoControl_->setText("Pause Demo");} });
    demoTimer_->start(1300);
    refresh();
}
void MainWindow::refresh()
{
    auto s = engine_->snapshot();
    processed_->setText(QString::number(s.processed));
    blocked_->setText(QString::number(s.blocked));
    pool_->setText(QString("%1 / 10").arg(s.availableAddresses));
    health_->setText(s.blocked ? "GUARDED" : "NOMINAL");
    int used = 10 - static_cast<int>(s.availableAddresses);
    usage_->setValue(used);
    leases_->setRowCount(0);
    for (const auto &l : s.leases)
    {
        int r = leases_->rowCount();
        leases_->insertRow(r);
        leases_->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(l.mac)));
        leases_->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(l.ip)));
        leases_->setItem(r, 2, new QTableWidgetItem(l.active ? "ACTIVE" : "RELEASED"));
    }
    devices_->setRowCount(0);
    for (const auto &d : s.devices)
    {
        int r = devices_->rowCount();
        devices_->insertRow(r);
        devices_->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(d.label)));
        devices_->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(d.mac)));
        devices_->setItem(r, 2, new QTableWidgetItem(d.trusted ? "SELF / TRUSTED" : "LEARNED"));
    }
    log_->clear();
    for (auto i = s.packetLog.rbegin(); i != s.packetLog.rend(); ++i)
    {
        auto *item = new QListWidgetItem(QString::fromStdString(*i));
        if (i->find("BLOCK") != std::string::npos)
            item->setForeground(QColor("#ff758f"));
        else if (i->find("PASS") != std::string::npos)
            item->setForeground(QColor("#56e0c2"));
        log_->addItem(item);
    }
}
void MainWindow::sendPacket()
{
    const QString x = message_->currentText();
    biosec::MsgType t = biosec::MsgType::Discover;
    if (x == "OFFER")
        t = biosec::MsgType::Offer;
    else if (x == "REQUEST")
        t = biosec::MsgType::Request;
    else if (x == "ACK")
        t = biosec::MsgType::Ack;
    else if (x == "NAK")
        t = biosec::MsgType::Nak;
    else if (x == "RELEASE")
        t = biosec::MsgType::Release;
    engine_->simulate(t, mac_->text().toStdString());
    refresh();
}
void MainWindow::runScenario()
{
    engine_->runScenario(scenario_->currentText().toStdString());
    refresh();
}
void MainWindow::runAll()
{
    auto r = engine_->runAllScenarios();
    QString summary;
    for (const auto &x : r)
        summary += QString::fromStdString(x.name) + ": " + (x.passed ? "PASS" : "FAIL") + "\n";
    QMessageBox::information(this, "Built-in scenario results", summary);
    refresh();
}
void MainWindow::resetEngine()
{
    engine_->reset();
    refresh();
}

#include "perfil.h"

#include "azimute_interaction_helpers.h"

#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

Perfil::Perfil(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Azimute"));
    resize(900, 560);

    auto *central = new QWidget(this);
    central->setObjectName(QStringLiteral("centralwidget"));
    central->setStyleSheet(QStringLiteral(
        "QWidget#centralwidget { background: #f1f4fa; }"
        "QLabel { color: #102a51; font-family: 'Segoe UI'; font-size: 13px; }"
        "QLabel#perfilTela { color: #dce7ff; background: transparent; font-size: 11px; }"
        "QLabel#tituloBloco { font-weight: 700; }"
        "QFrame#painelConteudo { background: white; border: 1px solid #e5eaf3; border-radius: 5px; }"
        "QListWidget#menuLateral { border: 0; background: #102a54; color: #dee8fa; padding: 8px 7px;"
        " font-family: 'Segoe UI'; font-size: 12px; outline: 0; }"
        "QListWidget#menuLateral::item { padding: 3px 4px; }"
        "QListWidget#menuLateral::item:selected { background: #f8faff; color: #102a54; border-radius: 3px; font-weight: 700; }"
        "QLineEdit { background: #f5f6f8; border: 1px solid #bec9d9; color: #152d50; padding: 5px; }"
        "QPushButton { background: #234e8c; color: white; font-weight: 600; border: 1px solid #234e8c;"
        " border-radius: 10px; padding: 4px 10px; }"
        "QPushButton#botaoSairSistema { background: #102a54; color: #dce7ff; border: 0;"
        " text-align: left; font-weight: 400; }"));
    setCentralWidget(central);

    auto *title = new QLabel(central);
    title->setObjectName(QStringLiteral("tituloTela"));
    auto *menu = new QListWidget(central);
    menu->setObjectName(QStringLiteral("menuLateral"));
    auto *content = new QFrame(central);
    content->setObjectName(QStringLiteral("painelConteudo"));
    auto *profile = new QLabel(tr("Dirigente da UEL"), central);
    profile->setObjectName(QStringLiteral("perfilTela"));
    auto *exitButton = new QPushButton(tr("Sair do sistema"), central);
    exitButton->setObjectName(QStringLiteral("botaoSairSistema"));

    AzimuteUi::applyResponsiveShell(central, title, menu, content, profile, exitButton);
    AzimuteUi::normalizeSidebar(menu, tr("Perfil"));
    AzimuteUi::connectExit(exitButton);

    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(14, 14, 14, 14);
    contentLayout->setSpacing(12);
    auto *heading = new QLabel(tr("Meu perfil"), content);
    heading->setObjectName(QStringLiteral("tituloBloco"));
    contentLayout->addWidget(heading);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(18);
    form->setVerticalSpacing(10);
    auto addField = [form, content](const QString &labelText, const QString &value) {
        auto *label = new QLabel(labelText, content);
        auto *field = new QLineEdit(value, content);
        field->setReadOnly(true);
        form->addRow(label, field);
    };
    addField(tr("Nome"), tr("Dirigente da UEL"));
    addField(tr("Papel"), tr("Dirigente da UEL"));
    addField(tr("Permissões"), tr("Gestão de usuários, atividades e participação"));
    contentLayout->addLayout(form);
    contentLayout->addStretch();
}

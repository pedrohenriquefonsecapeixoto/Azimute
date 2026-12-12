#pragma once

#include <QAbstractButton>
#include <QAbstractItemView>
#include <QApplication>
#include <QCompleter>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QObject>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

#include <initializer_list>
#include <functional>
#include <utility>

namespace AzimuteUi {

class ClickableLabelFilter final : public QObject
{
public:
    ClickableLabelFilter(QObject *parent, std::function<void()> callback)
        : QObject(parent)
        , callback(std::move(callback))
    {
    }

    ~ClickableLabelFilter() override = default;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::MouseButtonRelease && callback) {
            callback();
            return true;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    ClickableLabelFilter(const ClickableLabelFilter&) = delete;
    ClickableLabelFilter& operator=(const ClickableLabelFilter&) = delete;

    std::function<void()> callback;
};

inline void makeClickable(QLabel *label, std::function<void()> callback)
{
    if (!label)
        return;
    if (!label->text().startsWith(QStringLiteral("←")))
        label->setText(QObject::tr("← %1").arg(label->text()));
    label->setCursor(Qt::PointingHandCursor);
    label->setAlignment(Qt::AlignCenter);
    label->setMinimumWidth(label->sizeHint().width() + 14);
    label->setStyleSheet(QStringLiteral(
        "QLabel#perfilTela { background: #173d73; border: 1px solid #6f8fbe;"
        " border-radius: 5px; padding: 3px 8px; color: #dce7ff; }"
        "QLabel#perfilTela:hover { background: #234e8c; }"));
    label->setToolTip(QObject::tr("Ver perfil"));
    label->installEventFilter(new ClickableLabelFilter(label, std::move(callback)));
}

inline void showOutOfScope(QWidget *parent, const QString &action = {})
{
    const QString message = action.isEmpty()
                                ? QObject::tr("Fora do escopo da sprint")
                                : QObject::tr("Fora do escopo da sprint — %1").arg(action);
    QMessageBox::information(parent, QObject::tr("Azimute"), message);
}

inline void styleComboBox(QComboBox *combo)
{
    if (!combo)
        return;

    const QString comboStyle = QStringLiteral(
        "QComboBox { background: #f5f6f8; color: #152d50; border: 1px solid #bec9d9;"
        " padding-left: 4px; }"
        "QComboBox:disabled { background: #e9edf2; color: #66768a; }"
        "QComboBox QAbstractItemView { background: #ffffff; color: #152d50;"
        " selection-background-color: #dce7ff; selection-color: #102a54;"
        " border: 1px solid #bec9d9; }"
        "QComboBox QAbstractItemView::item { padding: 4px; }");
    combo->setStyleSheet(comboStyle);
    if (auto *view = combo->view())
        view->setStyleSheet(QStringLiteral(
            "QAbstractItemView { background: #ffffff; color: #152d50;"
            " selection-background-color: #dce7ff; selection-color: #102a54; }"
            "QAbstractItemView::item { padding: 4px; }"));
}

inline void styleComboBoxes(QWidget *root)
{
    if (!root)
        return;
    for (auto *combo : root->findChildren<QComboBox *>())
        styleComboBox(combo);
}

inline QStringList mainNavigationItems()
{
    return {QObject::tr("Usuários"), QObject::tr("Eventos e atividades"),
            QObject::tr("Registro de presença"), QObject::tr("Histórico de participação"),
            QObject::tr("Justificativas recebidas"), QObject::tr("Alertas"),
            QObject::tr("Justificar falta")};
}

inline void normalizeSidebar(QListWidget *menu, const QString &selectedRoute = {})
{
    if (!menu)
        return;
    menu->clear();
    const QStringList rotas = mainNavigationItems();
    menu->addItems(rotas);
    menu->setCurrentRow(rotas.indexOf(selectedRoute));
}

inline void abrirDetalhesAlerta(QWidget *parent, const QListWidgetItem *item)
{
    if (!item || !(item->flags() & Qt::ItemIsSelectable)) return;

    const QString motivo = item->data(Qt::UserRole).toString();
    QMessageBox detalhes(parent);
    detalhes.setWindowTitle(QObject::tr("Justificativa"));
    detalhes.setTextFormat(Qt::PlainText);
    detalhes.setText(motivo.isEmpty() ? item->text() : item->text() + QStringLiteral("\n\n") + motivo);
    detalhes.exec();
}

inline void applyResponsiveShell(QWidget *central, QLabel *title, QListWidget *menu,
                                 QWidget *content, QLabel *profile, QPushButton *exitButton)
{
    if (!central || !title || !menu || !content || !profile || !exitButton || central->layout())
        return;

    title->clear();
    title->setVisible(false);

    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *header = new QFrame(central);
    header->setObjectName(QStringLiteral("azimuteHeader"));
    header->setStyleSheet(QStringLiteral("QFrame#azimuteHeader { background: #102a54; }"));
    header->setMinimumHeight(46);
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(0, 0, 12, 0);
    headerLayout->setSpacing(0);
    headerLayout->addWidget(title, 1);
    headerLayout->addWidget(profile, 0, Qt::AlignVCenter | Qt::AlignRight);

    auto *body = new QHBoxLayout;
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(0);
    auto *sidebar = new QFrame(central);
    sidebar->setObjectName(QStringLiteral("azimuteSidebar"));
    sidebar->setStyleSheet(QStringLiteral("QFrame#azimuteSidebar { background: #102a54; }"));
    sidebar->setMinimumWidth(180);
    sidebar->setMaximumWidth(280);
    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);
    sidebarLayout->addWidget(menu, 1);
    sidebarLayout->addWidget(exitButton, 0);
    body->addWidget(sidebar, 0);
    body->addWidget(content, 1);

    root->addWidget(header, 0);
    root->addLayout(body, 1);
    exitButton->setCursor(Qt::PointingHandCursor);
    styleComboBoxes(central);
}

inline void enableEditor(QLineEdit *editor, const QStringList &suggestions = {})
{
    if (!editor)
        return;

    editor->setEnabled(true);
    editor->setReadOnly(false);
    editor->setFocusPolicy(Qt::StrongFocus);

    if (!suggestions.isEmpty()) {
        auto *completer = new QCompleter(suggestions, editor);
        completer->setCaseSensitivity(Qt::CaseInsensitive);
        completer->setFilterMode(Qt::MatchContains);
        completer->setCompletionMode(QCompleter::PopupCompletion);
        editor->setCompleter(completer);
    }
}

inline void enableButton(QAbstractButton *button)
{
    if (!button)
        return;

    button->setEnabled(true);
    button->setCursor(Qt::PointingHandCursor);
}

inline void connectExit(QAbstractButton *button)
{
    if (button)
        QObject::connect(button, SIGNAL(clicked()), qApp, SLOT(quit()));
}

inline bool requireFields(QWidget *parent,
                          std::initializer_list<std::pair<QLineEdit *, QString>> fields)
{
    for (const auto &field : fields) {
        if (!field.first || !field.first->text().trimmed().isEmpty())
            continue;

        QMessageBox::warning(parent, QObject::tr("Dados incompletos"),
                             QObject::tr("Preencha o campo %1.").arg(field.second));
        field.first->setFocus();
        return false;
    }

    return true;
}

}

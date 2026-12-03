#include "AboutDialog.h"
#include "GlassDialog.h"
#include "LayerPanelTokens.h"
#include "ToolbarControls.h"
#include <QCoreApplication>
#include <QDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

namespace compositor::ui {
namespace {
constexpr int aboutWidth = 520;
QString link(const QString& address, const QString& text) {
    return QString("<a style=\"color: %1; text-decoration: none;\" href=\"%2\">%3</a>").arg(layer_panel::accent, address, text);
}
// Paragraph spacing sits between paragraphs only, so nothing follows the last sentence.
QString aboutText() {
    const QStringList paragraphs{
        "由 Robbie Tilton 开发的 macOS 图像编辑器 Compositor 的独立 Windows 移植版。",
        "支持图层、蒙版、选区、绘画、调整、滤镜与离线背景移除；支持导入并处理相机 RAW 图像、多图景深合成，以及保存可编辑的 .comp 项目文件。",
        "由 " + link("https://x.com/Cengokill", "@Cengokill") + " 维护，Compositor Windows 会持续跟进原版 Compositor 的更新历史，通常每周发布一次更新。与 Mac 版功能完全对等及跨平台项目互通目前尚未完全验证。",
        link("https://github.com/robbietilton/Compositor", "原版 Compositor 项目") + "<br>Copyright Wonder Assembly LLC. MIT 开源协议。",
        "本独立移植版未获原版作者官方背书。",
        "Qt 及其他第三方依赖声明随本安装包一同提供。"};
    QString text;
    for (const auto& paragraph : paragraphs)
        text += QString("<p style=\"margin: %1px 0 0 0;\">%2</p>").arg(text.isEmpty() ? 0 : 10).arg(paragraph);
    return text;
}
}
QDialog* openAboutDialog(QWidget* parent) {
    auto* dialog = new QDialog(parent);
    dialog->setObjectName("aboutDialog");
    dialog->setWindowTitle("关于 Compositor");
    dialog->setWindowModality(Qt::WindowModal);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    auto* layout = new QVBoxLayout(dialog);
    layout->setContentsMargins(24, 22, 24, 20);
    layout->setSpacing(12);
    auto* heading = new QLabel("Compositor");
    heading->setProperty("glassHeading", true);
    auto* version = new QLabel("Compositor Windows " + QCoreApplication::applicationVersion());
    version->setObjectName("aboutVersion");
    version->setTextFormat(Qt::PlainText);
    // The version reads as part of the title, in the same ink.
    version->setStyleSheet(QString("color: %1;").arg(layer_panel::primary));
    auto* rule = new QFrame;
    rule->setProperty("glassRule", true);
    rule->setFixedHeight(1);
    layout->addWidget(heading);
    layout->addWidget(version);
    layout->addWidget(rule);
    auto* card = new QFrame;
    card->setObjectName("aboutCard");
    card->setProperty("glassCard", true);
    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(16, 14, 16, 14);
    auto* text = new QLabel(aboutText());
    text->setObjectName("aboutText");
    text->setWordWrap(true);
    text->setTextFormat(Qt::RichText);
    text->setTextInteractionFlags(Qt::TextBrowserInteraction);
    text->setOpenExternalLinks(true);
    cardLayout->addWidget(text);
    layout->addWidget(card);
    auto* buttons = new QHBoxLayout;
    buttons->addStretch();
    auto* close = new QPushButton("确定");
    close->setObjectName("aboutClose");
    close->setDefault(true);
    close->setProperty("primary", true);
    markPill(close);
    buttons->addWidget(close);
    layout->addLayout(buttons);
    QObject::connect(close, &QPushButton::clicked, dialog, &QDialog::accept);
    makeGlassDialog(dialog);
    // As tall as the wrapped text needs at this width: no spare room under the last sentence.
    dialog->setFixedSize(aboutWidth, dialog->layout()->totalHeightForWidth(aboutWidth));
    dialog->open();
    close->setFocus(Qt::OtherFocusReason);
    return dialog;
}
}

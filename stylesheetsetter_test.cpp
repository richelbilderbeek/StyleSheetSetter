// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QKeyEvent>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTimer>

#include "qtstylesheetsettermaindialog.h"
#include "qtstylesheetsettermenudialog.h"
#include "stylesheetsettermenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_menu_dialog()
{
  ribi::StyleSheetSetterMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"StyleSheetSetter", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"StyleSheetSetter"} ) == 1, "Without arguments, show the help");
  check(d.Execute( {"StyleSheetSetter", "-x"} ) == 0, "This tool cannot run from the command line");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtStyleSheetSetterMainDialog d("QDialog { color: #f00; }");
  d.show();
  QPlainTextEdit * const edit = d.findChild<QPlainTextEdit*>("stylesheet");
  check(edit->toPlainText() == "QDialog { color: #f00; }", "Show the stylesheet");
  edit->setPlainText("QDialog { color: #0f0; }");
  check(d.styleSheet() == "QDialog { color: #0f0; }", "Use the edited stylesheet");
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the dialog");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the dialog");
}

void test_qt_menu_dialog()
{
  ribi::QtStyleSheetSetterMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  check(d.isVisible(), "The menu is visible");
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}

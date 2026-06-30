#include <QApplication>
#include "gui.h"
#include "csvrepo.h"
#include "controller.h"
#include "tests.h"

int main(int argc, char* argv[]) {
    runTests();
    QApplication app(argc, argv);
    //auto repo = make_unique<CSVRepository>("C:/Users/Alex/Desktop/exports/tasks.csv");
    auto repo = make_unique<JSONRepository>("C:/Users/Alex/Desktop/exports/tasks.json");
    Controller controller(std::move(repo));
    MainWindow window(controller);
    window.show();
    return app.exec();
}
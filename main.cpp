#include "dash.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Dash dash;
    dash.show();

    return app.exec();
}

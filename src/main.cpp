#include "moduloConcre/Menu.h"
#include "../include/IFabrica.h"

int main() {
    IFabrica& fabrica = IFabrica::createFabrica();
    menu(fabrica);
    return 0;
}

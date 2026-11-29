#ifndef COMMON_TESTS_H
#define COMMON_TESTS_H

#include <cstdlib>
#include <iostream>
#include <vector>

inline void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FALLO: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

template<class ST>
void commonTests() {
    ST st(std::vector<int>{1, 3, -2, 8, -7});
    check(st.sumQuery(0, 4) == 3, "Suma total inicial en [0, 4]");
    check(st.sumQuery(0, 0) == 1, "Elemento unico en la posicion 0");
    check(st.sumQuery(2, 2) == -2, "Elemento unico negativo en la posicion 2");
    check(st.sumQuery(1, 3) == 9, "Suma de rango [1, 3]");
    check(st.sumQuery(2, 4) == -1, "Suma de rango [2, 4]");
    st.setValue(2, 3);
    check(st.sumQuery(2, 2) == 3, "Valor actualizado en posicion 2");
    check(st.sumQuery(1, 3) == 14, "Suma [1, 3] tras actualizar posicion 2");
    check(st.sumQuery(2, 4) == 4, "Suma [2, 4] tras actualizar posicion 2");
    check(st.sumQuery(0, 4) == 8, "Suma total tras actualizar posicion 2");
    std::cout << "Pruebas comunes superadas\n";
}

#endif

#ifndef COMMON_TESTS_H
#define COMMON_TESTS_H

#include <cstddef>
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
    ST st(std::vector<long long>{1, 3, -2, 8, -7});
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
    //Casos borde sugeridos por IA
    // Tamano 1 (caso borde minimo no vacio)
    {
        ST st1(std::vector<long long>{42});
        check(st1.sumQuery(0, 0) == 42, "Arreglo de tamano 1: consulta inicial");
        st1.setValue(0, -15);
        check(st1.sumQuery(0, 0) == -15, "Arreglo de tamano 1: actualizacion a negativo");
    }

    // Tamanos que no son potencia de dos (ramas asimetricas / huecos en arreglo plano)
    {
        ST st6(std::vector<long long>{4, 9, 2, 7, 5, 1});
        check(st6.sumQuery(0, 5) == 28, "Tamano 6: suma completa");
        check(st6.sumQuery(3, 5) == 13, "Tamano 6: subrango [3, 5]");
        st6.setValue(5, 10);
        check(st6.sumQuery(4, 5) == 15, "Tamano 6: actualizar ultima hoja");
        check(st6.sumQuery(0, 5) == 37, "Tamano 6: suma total tras actualizar ultima hoja");
    }

    // Arreglo vacio, rangos invertidos y posiciones fuera de rango
    {
        ST empty_st(std::vector<long long>{});
        check(empty_st.sumQuery(0, 0) == 0, "SegmentTree vacio devuelve 0");
        empty_st.setValue(0, 50);
        check(empty_st.sumQuery(0, 0) == 0, "Actualizar SegmentTree vacio no altera resultado");

        ST st3(std::vector<long long>{5, 10, 15});
        check(st3.sumQuery(2, 1) == 0, "Rango invertido l > r devuelve 0");
        st3.setValue(static_cast<std::size_t>(-1), 100);
        st3.setValue(3, 100);
        check(st3.sumQuery(0, 2) == 30, "Posiciones fuera de rango ignoradas");
    }

    std::cout << "Pruebas comunes superadas\n";
}

#endif

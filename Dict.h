#ifndef DICT_H
#define DICT_H

#include <string>
#include <stdexcept>

template <typename V>
class Dict {
public:
    // Destructor virtual (buena práctica en interfaces)
    virtual ~Dict() {}

    // Inserta el par key -> value
    virtual void insert(std::string key, V value) = 0;

    // Busca y devuelve el valor asociado a key
    virtual V search(std::string key) = 0;

    // Elimina el par key -> value y devuelve el valor eliminado
    virtual V remove(std::string key) = 0;

    // Devuelve el número de entradas del diccionario
    virtual int entries() = 0;
};

#endif

#ifndef ALGORITMI_H
#define ALGORITMI_H
#include<vector>
#include <cstddef>
#include<utility>
#include<random>

#define POCHI_ELEMENTI 16
namespace algoritmi
{
    template <typename valoreVettore, typename confronto>
    void insertionSort(std::vector<valoreVettore>&v, confronto tipoConfronto)
    {
        for(std::size_t i = 1; i<v.size(); i++)
            {
                valoreVettore chiave = std::move(v[i]);
                std::size_t indicePrecedente = i;
                while(indicePrecedente > 0 && tipoConfronto(chiave, v[indicePrecedente-1]))
                {
                    v[indicePrecedente] = std::move(v[indicePrecedente-1]);
                    indicePrecedente--;
                }
                v[indicePrecedente] = std::move(chiave);
            }
    }

    template <typename valoreVettore, typename Confronto>
    std::size_t partition(std::vector<valoreVettore>& v, std::size_t inizio, std::size_t fine, Confronto meno)
    {
        std::size_t ultimo = fine - 1;    
        std::size_t i = inizio;

        for (std::size_t j = inizio; j < ultimo; ++j)
        {
            if (!meno(v[ultimo], v[j]))   
            {
                std::swap(v[i], v[j]);
                ++i;
            }
        }
        std::swap(v[i], v[ultimo]);
        return i;
    }

    template <typename valoreVettore, typename Confronto>
    std::size_t randomizedPartition(std::vector<valoreVettore>& v, std::size_t inizio, std::size_t fine, Confronto meno, std::mt19937& generatore)
    {
        std::uniform_int_distribution<std::size_t> distribuzione(inizio, fine - 1);
        std::swap(v[distribuzione(generatore)], v[fine - 1]);
        return partition(v, inizio, fine, meno);
    }

    template <typename valoreVettore, typename Confronto>
    void randomizedQuickSort(std::vector<valoreVettore>& v, std::size_t inizio, std::size_t fine, Confronto meno, std::mt19937& generatore)
    {   
        if (fine - inizio <= POCHI_ELEMENTI)
        {
            insertionSort(v, meno);
            return;
        }
        std::size_t q = randomizedPartition(v, inizio, fine, meno, generatore);
        randomizedQuickSort(v, inizio, q, meno, generatore);       
        randomizedQuickSort(v, q + 1, fine, meno, generatore);     
    }

    template <typename valoreVettore, typename Confronto>
    void randomizedQuickSort(std::vector<valoreVettore>& v, Confronto meno)
    {
        std::mt19937 generatore(std::random_device{}());
        randomizedQuickSort(v, 0, v.size(), meno, generatore);
    }
};
#endif

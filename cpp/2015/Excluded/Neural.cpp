// copyright Robert Orton 2023, all rights reserved.

/* This program is my attempt to implement a c++ neural network model. */
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include "Neural.hpp"

/// @brief class to model axons in a neural network.
class Axon
{
public:
    Axon()
    {
        std::cout << "Axon constructor called. " << this << "\n";
        id = this;
        value = 0;
        weight = 0;
    }
    ~Axon()
    {
        std::cout << "Axon destructor called.\n";
        connections.clear();
        connections.shrink_to_fit();
    }
    // Axon(const Axon &axon)
    // {
    //     std::cout << "Axon copy constructor called.\n";
    //     value = axon.value;
    //     weight = axon.weight;
    //     connections = axon.connections;
    //     id = axon.id;
    // }

    bool connect(const Dendrite *dendrite)
    {
        // connections.push_back(dendrite);

        connections.emplace_back(dendrite);
        return true;
    };
    bool disconnect(const Dendrite *dendrite)
    {
        auto it = std::find(begin(connections), end(connections), dendrite);
        if (it != end(connections))
        {
            connections.erase(it);
            connections.shrink_to_fit();
            return true;
        }
        return false;
    };
    friend class Neurone;
    friend class Dendrite;

private:
    void update(const float *input) { value += *input * weight; };
    float value;
    float weight;
    std::vector<Dendrite *> connections;
    Axon *id;
};

/// @brief class to model dendrites in a neural network.
class Dendrite
{
public:
    Dendrite(){};
    ~Dendrite(){};
    friend class Neurone;
    void update(const float *input)
    {
        for (auto axon : connections)
        {
            axon->update(input);
        }
    };

private:
    std::vector<Axon *> connections;
};

/// @brief class to model a neurone.
class Neurone
{
public:
    Neurone()
    {
        std::cout << "Neurone constructor called.\n";
        value = 0;
        axons.clear();
        axons.shrink_to_fit();
        dendrites.clear();
        dendrites.shrink_to_fit();
    };
    ~Neurone()
    {
        std::cout << "Neurone destructor called.\n";
        axons.clear();
        axons.shrink_to_fit();
        dendrites.clear();
        dendrites.shrink_to_fit();
    };

    void Activate()
    {
        std::cout << "Neurone activated.\n";
        // walk my Axons taking values and summing to my value then fire dendrites
        // value = std::accumulate(axons.begin(), axons.end(), value, &Axon::value);
        for (const Axon *axon : axons)
        {
            value += axon->value;
        }

        for (Dendrite *dendrite : dendrites)
        {
            dendrite->update(&value);
        }
    };

private:
    float value;
    std::vector<Axon *> axons;
    std::vector<Dendrite *> dendrites;
};

/// @brief class to model a neural network.
class Neuralnet
{
public:
    Neuralnet() { std::cout << "Neuralnet constructor called.\n"; };
    ~Neuralnet() { std::cout << "Neuralnet destructor called.\n"; };
    Neuralnet(int num_inputs, int num_hidden, int num_outputs)
    {
        std::cout << "Neuralnet constructor called.\n";
        std::cout << "Number of inputs: " << num_inputs << "Number of Hidden: " << num_hidden << "Number of outputs: " << num_outputs << std::endl;
    }

private:
};

/**
 * Main function for the program.
 *
 * @return integer value indicating the exit status of the program
 */
int main()
{
    Neuralnet nn;

    return 0;
};

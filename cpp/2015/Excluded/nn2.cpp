#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
#define ATTENUATION 0.05
#define BRAINGROWTHFACTOR 1000
#define NEURONGROWTHFACTOR 1000
#define AXIONGROWTHFACTOR 1000
#define DENDRITEGROWTHFACTOR 1000
#define GROWNOW -1
class Dendrite;
class Neuron;
class Sensor;
class Axion
{
public:
    Axion()
    {
        attenuation = ATTENUATION;
        input = 0;
        activecount = 0; // triggers seek dendrite or remain as input  if I don't get activated I will seek connections.
        seekcount = 0;
        cout << "Axion-c ";
    };
    ~Axion()
    {
        connections.erase(connections.begin(), connections.end());
        connections.shrink_to_fit();
        cout << "Axion-d ";
    };

    /**
     * Updates the input, active count, and attenuation based on the given value.
     *
     * @param value a pointer to a float value to update the input with
     *
     * @throws None
     */
    void zap(const float *value)
    {
        input += *value * attenuation;
        activecount += 1;
        attenuation *= 1.001;
    };

    /**
     * Drains the value of the attenuation.
     *
     * @throws ErrorType description of error
     */
    void drain()
    {
        attenuation *= 0.999;
    };

    friend Neuron;
    friend Sensor;

private:
    float attenuation; // how much to boost or dampen the input when zapped
    float input;
    int activecount;                // how many times this axion has been activated used by neuron to determine growth metric.
    int seekcount;                  // this is a length value to represent the relative location of the axion.
    vector<Dendrite *> connections; // if I have no connections I am implicityly an input
    // location of this axion

    void set(float x) { input = x; };
    float get() { return input; };
    /**
     * Returns the active count.
     *
     * @return the active count, or -1 if the active count is divisible by AXIONGROWTHFACTOR
     */
    int whatactivecount()
    {
        if (activecount % AXIONGROWTHFACTOR == 0)
        {
            return GROWNOW;
        }
        else
        {
            return activecount;
        }
    };
    void connect(Dendrite *dendrite) { connections.push_back(dendrite); };
    void disconnect(Dendrite *dendrite)
    {
        connections.erase(
            find(connections.begin(), connections.end(), dendrite));
        connections.shrink_to_fit();
    };
};

class Dendrite
{
public:
    Dendrite()
    {
        output = 0;
        activecount = 0; // triggers seek axion
        cout << "Dendrite-c ";
    };
    ~Dendrite()
    {
        connections.erase(connections.begin(), connections.end());
        connections.shrink_to_fit();
        cout << "Dendrite-d ";
    };
    friend Neuron;

private:
    float output;
    int activecount;
    vector<Axion *> connections;
    // location of this dendrite

    /**
     * Calculates the active count.
     *
     * @return -1 if the active count is divisible by DENDRITEGROWTHFACTOR,
     * otherwise returns the active count.
     */
    int whatactivecount()
    {
        if (activecount % DENDRITEGROWTHFACTOR == 0)
        {
            return GROWNOW;
        }
        else
        {
            return activecount;
        }
    };
    void connect(Axion *axion) { connections.push_back(axion); };
    void disconnect(Axion *axion)
    {
        connections.erase(find(connections.begin(), connections.end(), axion));
        connections.shrink_to_fit();
    };
    void zap(const float *value)
    {
        output += *value;
        activecount += 1; // active increase because used dendrite
        for (auto axion : connections)
        {
            axion->zap(&output);
        };
    };
    /**
     * Drains the specified value from the output, activecount, then drains connected axions.
     *
     * @param value a pointer to the value to be drained
     *
     * @throws None
     */
    void drain(const float *value)
    {
        output -= *value;
        activecount -= 1; // did nothing this time so attrophied
        for (auto axion : connections)
        {
            axion->drain();
        };
    }
};
class Brain;
class Neuron
{
public:
    Neuron()
    {
        activecount = 0;
        growcount = 0;
        cout << "Neuron-c ";
        axions.push_back(new Axion);
        dendrites.push_back(new Dendrite);
    };
    ~Neuron()
    {
        cout << "Neuron-d ";
        axions.erase(axions.begin(), axions.end());
        dendrites.erase(dendrites.begin(), dendrites.end());
    };
    void process() { this->Activate(); };
    void process(float learning) { this->Reenforce(learning); };

    /**
     * Grows the vector of Axion objects by the specified amount.
     *
     * @param by The number of Axion objects to add to the vector.
     *
     * @return The result of calling the findinputs() function.
     *
     * @throws None
     */
    vector<Axion *> growAnAxion(size_t by)
    {
        for (size_t i = 0; i < by; i++)
        {
            axions.push_back(new Axion);
        }
        return findInputAxions();
    }

    /**
     * Grows a specified number of dendrites.
     *
     * @param by the number of dendrites to grow
     *
     * @return a vector of output dendrites
     *
     * @throws ErrorType description of error
     */
    vector<Dendrite *> growAnDendrite(size_t by)
    {
        for (size_t i = 0; i < by; i++)
        {
            dendrites.push_back(new Dendrite);
        }
        return findOutputDendrites();
    }
    /**
     * Grow the neural network by adding new axions and dendrites based on growth factors.
     *
     * @throws ErrorType if an error occurs during the growth process.
     */
    void grow()
    {
        if (growcount > NEURONGROWTHFACTOR)
        {
            growcount = 0;
            // work through the axions and figure out growth steps.
            for (auto axion : axions)
            {

                // auto axionsum = std::accumulate(
                //     axions.begin(), axions.end(), 0,
                //     [](auto accumulator, auto &vectorElement) -> auto
                //     {
                //         return accumulator + vectorElement->whatactivecount();
                //     });
                // if (axionsum > AXIONGROWTHFACTOR)
                // {
                //     axions.push_back(new Axion);
                // };

                auto dendritesum = std::accumulate(
                    dendrites.begin(), dendrites.end(), 0,
                    [](auto accumulator, auto &vectorElement) -> auto
                    {
                        return accumulator + vectorElement->whatactivecount();
                    });
                if (dendritesum > DENDRITEGROWTHFACTOR)
                {
                    dendrites.push_back(new Dendrite);
                };
            };
        };
    }

    /**
     * Set an input value for the Axion object.
     *
     * @param inputdata a pointer to the input data
     * @param axion     a pointer to the Axion object
     *
     * @return true if the input value was successfully set
     *
     * @throws None
     */
    bool setAnInput(float *inputdata, Axion *axion)
    {
        axion->set(*inputdata);
        return true;
    };
    /**
     * Retrieves the outputs from the dendrites that are outputs (ie no connections).
     *
     * @return vector<float *> - A vector containing pointers to the outputs.
     */
    vector<float *> getoutputs()
    {
        vector<Dendrite *> outputs = findOutputDendrites();
        vector<float *> ret;

        transform(outputs.begin(), outputs.end(), back_inserter(ret), [](auto &dendrite)
                  { return &dendrite->output; });

        return ret;
    };
    friend Brain;

private:
    vector<Axion *> axions;
    vector<Dendrite *> dendrites;
    int activecount; // how many times activated.
    int growcount;   // how many times since last grow cycle we have been
                     // activated.

    /**
     * Returns a vector of pointers to Axion objects that have no connections to dendrites.
     *
     * @return A vector of pointers to Axion objects.
     */
    vector<Axion *> findInputAxions()
    {
        vector<Axion *> ret;
        for (auto axion : axions)
        {
            if (axion->connections.size() == 0)
            {
                ret.push_back(axion);
            };
        };
        return ret;
    }

    /**
     * Retrieves the outputs dendrites in the form of a vector of Dendrite pointers.
     *
     * @return A vector of Dendrite pointers representing the outputs of the dendrites.
     */
    vector<Dendrite *> findOutputDendrites()
    {
        vector<Dendrite *> ret;
        for (auto dendrite : dendrites)
        {
            if (dendrite->connections.size() == 0)
            {
                ret.push_back(dendrite);
            };
        };
        return ret;
    }

    void Activate()
    {
        activecount += 1;
        // collect my axion inputs (weighted by attenuation in Axion)
        auto sum = std::accumulate(
            axions.begin(), axions.end(), (float)0.0,
            [](auto accumulator, auto &vectorElement) -> auto
            {
                return accumulator +
                       static_cast<float>(vectorElement->get());
            });
        // we are well charged either way so we can zap
        if (sum > 1 || sum < -1)
        {
            for (auto dendrite : dendrites)
            {
                dendrite->zap(&sum);
            }
        }
        else // we are not well charged so drain
        {
            for (auto dendrite : dendrites)
            {
                dendrite->drain(&sum);
            }
        };
    };
    void Reenforce(const float learning)
    {
        for (auto axion : axions)
        {
            axion->attenuation += learning;
        };
    };
    // location of this neuron use a metric to join to axions some how.
};

class Brain
{
public:
    Brain() { cells.push_back(new Neuron); };
    ~Brain(){};
    void think(){

    };

    bool setinputs(vector<float *> datain)
    {
        // review all the cells and find the axions that are inputs and return them to a vector
        vector<Axion *> inputs;
        for (auto cell : cells)
        {
            vector<Axion *> cellinputs = cell->findInputAxions();
            transform(cellinputs.begin(), cellinputs.end(), back_inserter(inputs), [](auto &axion) -> auto);
        };
        // if we have enough inputs then we want to set them through the sensor class
        if (inputs.size() > 0 && inputs.size() > datain.size())
        {
            for (auto i = 0; i < datain.size(); i++)
            {
                inputs[i]->set(datain[i]);
            }

            return true;
        }
        else
        {
            return false;
        };
    };
    vector<float *> getoutputs()
    {
        vector<float *> ret = {};
        for (auto cell : cells)
        {
            vector<float *> celloutputs = cell->getoutputs();
            for (auto dendrite : celloutputs)
            {
                ret.push_back(&());
            };
        };
        return ret;
    };

private:
    vector<Neuron *> cells; // are made up from Neurons with axions and dendrites
};

class Sensor
{
public:
    Sensor(){};
    ~Sensor(){};
    void setinput(<Axion *> axion, <float *> datain)
    {
        axion->set(datain);
    };
};

int main()
{
    cout << "Hello \n";
    Brain brain;
    return 254;
}

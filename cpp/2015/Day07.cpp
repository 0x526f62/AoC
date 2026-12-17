/* C++ application to workout the AoC 2015 day 07 problem. */
#include <fstream>
#include <iostream>
#include <regex>
#include <string>

#include "common.hpp"

/**
 * struct used to decode a string into an instruction
 */
struct Wire;
struct Gate {
  enum Action { NOT, AND, OR, LSHIFT, RSHIFT, ActionUnknown };
  Action action;
  std::vector<Wire *> inputs;
  std::vector<Wire *> outputs;
};

struct Wire {
  enum Type { WIRE, VALUE, TypeUnknown };
  std::string wireName;
  Type type;
  uint16_t value;
};

struct Circuit {
  std::vector<Gate *> gates;
};

/**
 * Check that the circuit contains a wire with the specified name
 */
Wire *findWire(const Circuit *circuit, const std::string &wireName) {
  for (const Gate *gate : circuit->gates) {
    for (Wire *outputWire : gate->outputs) {
      if (outputWire->wireName == wireName) {
        std::cout << " FFF: " << outputWire->wireName;
        return outputWire;
      }
    }
    for (Wire *inputWire : gate->inputs) {
      if (inputWire->wireName == wireName) {
        std::cout << " FFF: " << inputWire->wireName;
        return inputWire;
      }
    }
  }
  return std::move(new Wire{wireName, Wire::TypeUnknown, 0});
}

Gate *makeGate(Circuit *circuit) {
  Gate *gate = new Gate;
  circuit->gates.push_back(gate);
  return gate;
}
/**
 * decode the given string returning the instruction using the following
 * template
 */
void decode(const std::string *s, Circuit *circuit) {
  std::regex re{
      "(|[a-z]+|[0-9]+)(| )(NOT|AND|OR|LSHIFT|RSHIFT|)(| )([a-z]+|[0-9]+) -> "
      "([a-z]+)"};
  std::regex al{"([a-z]+)"};
  std::regex nu{"([0-9]+)"};
  std::smatch match, rematch;
  if (std::regex_match(*s, match, re)) {
    // looks like we got a gate so
    Gate *gate = makeGate(circuit);
    // extract the match data
    std::string s1 = match[1].str();
    std::string s3 = match[3].str();
    std::string s5 = match[5].str();
    std::string s6 = match[6].str();

    // check we are not or not
    if (s3 == "NOT" || s3 == "") {
      gate->action = Gate::NOT;
    } else {
      // we can check first match for wire or value
      if (std::regex_match(s1, rematch, al)) {
        // new wire??
        Wire *wire1 = findWire(circuit, rematch[1].str());
        gate->inputs.push_back(wire1);
        std::cout << " W1: " << wire1->wireName;

      } else if (std::regex_match(s1, rematch, nu)) {
        // new value!
        Wire *wire1 = findWire(circuit, rematch[1].str());
        wire1->value = static_cast<uint16_t>(std::stoi(rematch[1].str()));
        wire1->type = Wire::VALUE;
        gate->inputs.push_back(wire1);
        std::cout << " V1: " << wire1->wireName;
      } else {
        std::cout << "  WTF s1???" << *s << std::endl;
      };
    };
    // check second match for wire or value
    if (std::regex_match(s5, rematch, al)) {
      // new wire??
      Wire *wire2 = findWire(circuit, rematch[1].str());
      gate->inputs.push_back(wire2);
      std::cout << " W2: " << wire2->wireName;
    } else if (std::regex_match(s5, rematch, nu)) {
      // new value!
      Wire *wire2 = findWire(circuit, rematch[1].str());
      wire2->value = static_cast<uint16_t>(std::stoi(rematch[1].str()));
      wire2->type = Wire::VALUE;
      gate->inputs.push_back(wire2);
      std::cout << " V2: " << wire2->wireName;
    } else {
      std::cout << "  WTF s5???" << *s << std::endl;
    };
    // check sixth match for wire
    if (std::regex_match(s6, rematch, al)) {
      // new wire??
      Wire *wire3 = findWire(circuit, rematch[1].str());
      gate->outputs.push_back(wire3);
      std::cout << " W3: " << wire3->wireName;
    } else {
      std::cout << "  WTF s6???" << *s << std::endl;
    }
    // resolve the gate function
    if (s3 == "AND") gate->action = Gate::AND;
    if (s3 == "OR") gate->action = Gate::OR;
    if (s3 == "LSHIFT") gate->action = Gate::LSHIFT;
    if (s3 == "RSHIFT") gate->action = Gate::RSHIFT;
  };
}

bool operate(Gate *gate) {
  switch (gate->action) {
    case Gate::NOT:
      if (gate->inputs[0]->type == Wire::VALUE) {
        gate->outputs[0]->value = !gate->inputs[0]->value;
        gate->outputs[0]->type = Wire::VALUE;
        return true;
      };
      break;
    case Gate::AND:
      if (gate->inputs[0]->type == Wire::VALUE &&
          gate->inputs[1]->type == Wire::VALUE) {
        gate->outputs[0]->value =
            gate->inputs[0]->value && gate->inputs[1]->value;
        gate->outputs[0]->type = Wire::VALUE;
        return true;
      };
      break;
    case Gate::OR:
      if (gate->inputs[0]->type == Wire::VALUE &&
          gate->inputs[1]->type == Wire::VALUE) {
        gate->outputs[0]->value =
            gate->inputs[0]->value || gate->inputs[1]->value;
        gate->outputs[0]->type = Wire::VALUE;
        return true;
      };
      break;
    case Gate::LSHIFT:
      if (gate->inputs[0]->type == Wire::VALUE &&
          gate->inputs[1]->type == Wire::VALUE) {
        gate->outputs[0]->value = gate->inputs[0]->value
                                  << gate->inputs[1]->value;
        gate->outputs[0]->type = Wire::VALUE;
        return true;
      };

      break;
    case Gate::RSHIFT:
      if (gate->inputs[0]->type == Wire::VALUE &&
          gate->inputs[1]->type == Wire::VALUE) {
        gate->outputs[0]->value =
            gate->inputs[0]->value >> gate->inputs[1]->value;
        gate->outputs[0]->type = Wire::VALUE;
        return true;
      };
      break;
    case Gate::ActionUnknown:
      std::cout << "WTF cant operate gate." << std::endl;
      break;
  }
  return false;
}
/**
 * evaluate the circuit by iterating over the gates untill all inputs are
 * converted to values return the value of the wire with the name provided
 */
int evaluate(const Circuit *circuit, const std::string &wireName) {
  bool done = false;
  int failcount = 0;
  while (!done) {
    for (auto gate : circuit->gates) {
      if (!operate(gate)) {
        failcount++;
      } else {
        done = true;
      }
    }
    if (failcount > 0) done = false;
  }
  return findWire(circuit, wireName)->value;
}

bool Day07_first_solution(std::fstream &file) {
  std::cout << "First Solution" << std::endl;
  std::string line;
  Circuit circuit;
  while (std::getline(file, line)) {
    // std::cout << line << std::endl;
    decode(&line, &circuit);
  }
  std::cout << std::endl
            << "the value (a) is : " << evaluate(&circuit, "a") << std::endl;

  return true;
}
bool Day07_second_solution(std::fstream &file) {
  std::cout << "Second Solution" << std::endl;

  std::string line;
  Circuit circuit;

  while (std::getline(file, line)) {
    // std::cout << line << std::endl;
  }

  std::cout << "   " << 0 << std::endl;

  return true;
}

/**
 * The main function of the C++ program.
 *
 * @param argc the number of command-line arguments
 * @param argv an array of command-line arguments
 * @return the exit status of the program
 */
int main(void) {
  // open the file data/Day06.txt
  std::fstream file("../data/Day07.txt", std::ios::in);
  if (!file) {
    std::cout << "Error opening file" << std::endl;
    return 1;
  } else {
    std::cout << "Opened file\n";
    Day07_first_solution(file);
    file.clear();
    file.seekg(0, std::ios::beg);
    if (!file.fail()) {
      Day07_second_solution(file);
      file.close();
    }

    return 0;
  }
}
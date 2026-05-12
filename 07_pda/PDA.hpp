#pragma once
#include <stack>
#include <string>
#include <vector>

class PDA
{
public:
    // as always: do NOT change the public interface
    
    enum class Language {
      HAIRPIN, ///< accepts RNA Hairpins
      BRACKETS ///< Zusatzaufgabe
    };

    enum class State {
      IN_PROGRESS = 0, ///< sequence is valid so far, but not complete
      SUCCESS = 1,     ///< currently in accepting state, i.e. stack is empty after reading final $ symbol
      FAIL = 2         ///< sequence is not in language
    };

    /// Constructor, which specifies which language to check (HAIRPIN by default)
    /// and internally builds up the production rules
    PDA(const Language l = Language::HAIRPIN);
    
    /// Read the next symbol and internally traverse states
    /// If a fail state was reached in the previous call, the fail state will be maintained
    /// @param a The symbol to read
    /// @return current state of PDA
    State next(const char a);
    
    /// Reset the automaton to a state as if newly constructed
    /// I.e. init stack and set state to s0 (IN_PROGRESS).
    void reset();

    
protected:
  // YOUR Member variables and functions here

    std::stack<char,std::vector<char>> stack_;      // was macht der Stack? 
    State state_; 

    // Transition functions = Production rules? 
    struct Rule_ {
        char input;
        State state;
        char stack_top;
        State new_state;
        std::string new_stack;

        bool matches(char i, State s, char top) const; 
    };

    std::vector<Rule_> rules_;

    std::vector<char> terminals_;
    bool is_terminal(const char top, const std::vector<char> terminals) const;
};


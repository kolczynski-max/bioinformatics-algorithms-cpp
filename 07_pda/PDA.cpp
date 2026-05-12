#include "PDA.hpp"

PDA::PDA(const Language l){
    reset(); 
    PDA::terminals_ = {'a', 'c', 'g', 'u'}; 
    PDA::rules_ = { Rule_{'a', State::IN_PROGRESS, '$', State::IN_PROGRESS, "uPa"},
                    Rule_{'c', State::IN_PROGRESS, '$', State::IN_PROGRESS, "gPc"},
                    Rule_{'g', State::IN_PROGRESS, '$', State::IN_PROGRESS, "cPg"}, 
                    Rule_{'u', State::IN_PROGRESS, '$', State::IN_PROGRESS, "aPu"},
                    Rule_{'a', State::IN_PROGRESS, 'P', State::IN_PROGRESS, "uVa"},
                    Rule_{'c', State::IN_PROGRESS, 'P', State::IN_PROGRESS, "gVc"},
                    Rule_{'g', State::IN_PROGRESS, 'P', State::IN_PROGRESS, "cVg"},
                    Rule_{'u', State::IN_PROGRESS, 'P', State::IN_PROGRESS, "aVu"}, 
                    Rule_{'a', State::IN_PROGRESS, 'V', State::IN_PROGRESS, "uWa"},
                    Rule_{'c', State::IN_PROGRESS, 'V', State::IN_PROGRESS, "gWc"},
                    Rule_{'g', State::IN_PROGRESS, 'V', State::IN_PROGRESS, "cWg"},    
                    Rule_{'u', State::IN_PROGRESS, 'V', State::IN_PROGRESS, "aWu"},
                    Rule_{'g', State::IN_PROGRESS, 'W', State::IN_PROGRESS, "aXg"},
                    Rule_{'a', State::IN_PROGRESS, 'X', State::IN_PROGRESS, "aa" },
                    Rule_{'c', State::IN_PROGRESS, 'X', State::IN_PROGRESS, "ac" },
                   //Rule_{'$', State::IN_PROGRESS, '$', State::SUCCESS, ""}
    }; 
}   
   
PDA::State PDA::next(const char a){                               
    if(stack_.empty() && (a == '$')){                                   // wenn Stack leer ist und Seqeunz durchgelaufen ist
        return State::SUCCESS; 
    }
    char top = stack_.top(); 
    stack_.pop(); 
    if(is_terminal(top, terminals_)){ 
        if(top == a){
            return State::IN_PROGRESS; 
        } else{
            return State::FAIL; 
        }
    }
    for(auto r: rules_){
        if(r.matches(a, state_, top)){  
            for (int i = 0; i < r.new_stack.length() - 1; i++){
                stack_.push(r.new_stack[i]);                             //update Stack  
            } 
            state_ = r.new_state;                                        //change State 
            return state_;                                               
        } 
    }
    return State::FAIL; 
}

void PDA::reset(){
    while (!(stack_.empty())){
        stack_.pop(); 
    } 
    stack_.push('$');
    state_ = State::IN_PROGRESS; 
}

bool PDA::Rule_::matches(char i, State s, char top) const{
    return ((i == input) && (s == state) && (top == stack_top)); 
}

bool PDA::is_terminal(const char top, const std::vector<char> terminals) const{
    for(auto x: terminals){
        if (x == top){
            return true; 
        }
    }
    return false; 
}
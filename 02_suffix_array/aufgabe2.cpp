#include "aufgabe2.hpp"
#include <iostream>

uint32_t getlr(const std::string_view& a,const std::string_view& b){
    uint32_t count = 0;
    uint32_t min = std::min(a.size(),b.size());
    while(count < min  && a[count]==b[count]){
        count++;
    }
    return count;
}

std::string_view as_string_view(const std::string_view& text, const uint32_t& s, const uint32_t& e){
    std::string_view sub_view = text.substr(s,e);
    return sub_view;
}


int32_t lpsearch(const std::string& query, const std::vector<uint32_t>& sa, const std::string& text){
    const uint32_t ql = query.length();
	if (query <= as_string_view(text,sa[0], ql)){     // query ist kleiner als alles (bzw das kleinste Element) im SA
		return 0;
	}
	else if (query > as_string_view(text, sa[sa.size() - 1], ql)){ // query ist größer als alles (bzw das größte Element) im SA -> nicht drin
		return sa.size();
	}
	else{
        uint32_t mlr;
        uint32_t l = 0;
        uint32_t r = 0;
	    uint32_t L = 1;
	    uint32_t R = text.length() - 1;
        uint32_t M;
		while(R - L > 1){
            mlr = std::min(l,r);
            M = (L + R) / 2;
            std::string_view s = as_string_view(query, mlr, ql - mlr);       // immer bis zum ende der query
            std::string_view t = as_string_view(text, sa[M+mlr], ql - mlr);  
			if(s <= t){
				r = getlr(s,t);                                   
                R = M;
            }
            else{
                l = getlr(s,t);
				L = M;
            }
		}
        return R;
	}
}


int32_t rpsearch(const std::string& query, const std::vector<uint32_t>& sa, const std::string& text){
    uint32_t ql = query.length();
	if (query >= as_string_view(text,sa[sa.size() - 1],ql)){
	    return sa.size()-1;
	}
	else if (query < as_string_view(text,sa[0],ql)){
		return -1;
	}
	else{
        uint32_t mlr;
        uint32_t l = 0;
        uint32_t r = 0;
	    uint32_t L = 1;
        uint32_t R = text.length() - 1;
        uint32_t M;
        while (R - L > 1){
            mlr = std::min(l,r);
            M = (L + R) / 2;
            std::string_view s = as_string_view(query, mlr, ql-mlr);
            std::string_view t = as_string_view(text, sa[M+mlr] ,ql-mlr);
	        if (s >= t){
                l = getlr(s,t);
	            L = M;
            }
            else{
                r = getlr(s,t);
                R = M;
	        }
		}
        return L;
    } 
}


void construct(std::vector<uint32_t>& sa, const std::string& text){
    sa.clear();                  
    if(text.empty()){
        return;
    }
    uint32_t tl = text.length();
    for (uint32_t i = 0; i < tl; ++i) {
        sa.push_back(i);
    }

    std::sort(sa.begin(), sa.end(), [&text] (uint32_t const& a, uint32_t const& b) {          // mit lamda Funktion
        uint32_t i = 0;
        while(text[a+i] == text[b+i] && i < (text.length() -a) && i < text.length() -b) {
            i++;
        }
        return text[a+i] < text[b+i];  
    });
}

 
void find(const std::string& query, const std::vector<uint32_t>& sa, const std::string& text, std::vector<uint32_t>& hits) {
    hits.clear();

    if(query.empty() || text.empty() || query.length() > text.length()) {
        return;
    }
    if(query == text){
        hits.push_back(0);
        return;
    }

    int32_t lp = lpsearch(query, sa, text);
    int32_t rp = rpsearch(query, sa, text);
    //std::cout << lp << '\n';
    //std::cout << rp << '\n';

    //if(!(rp == 0 && lp == 0)){   
    for(uint32_t j = lp; j <= rp; j++){
        hits.push_back(sa[j]);
    }
    // }
    std::sort(hits.begin(), hits.end());
}
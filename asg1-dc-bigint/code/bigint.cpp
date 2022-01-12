// $Id: bigint.cpp,v 1.2 2021-12-28 14:11:26-08 - - $

#include <cstdlib>
#include <exception>
#include <stack>
#include <stdexcept>
using namespace std;

#include "bigint.h"

bigint::bigint (long that): uvalue (that), is_negative (that < 0) {
   DEBUGF ('~', this << " -> " << uvalue)
}

bigint::bigint (const ubigint& uvalue_, bool is_negative_):
                uvalue(uvalue_), is_negative(is_negative_) {
}

bigint::bigint (const string& that) {
   is_negative = that.size() > 0 and that[0] == '_';
   uvalue = ubigint (that.substr (is_negative ? 1 : 0));
}

bigint bigint::operator+ () const {
   return *this;
}

bigint bigint::operator- () const {
   return {uvalue, not is_negative};
}

bigint bigint::operator+ (const bigint& that) const {
   ubigint result;
   if(this.is_negative == that.is_negative){
       result {uvalue + that.uvalue};
       result.is_negative = this.is_negative;
   }else{
       if(this.is_negative){
          result {that.uvalue - uvalue};
          result.is_negative = that.is_negative;
       }else{     
          result {uvalue - that.uvalue};
          result.is_negative = this.is_negative;
       }
   }
   return result;
}

bigint bigint::operator- (const bigint& that) const {
   ubigint result;
   if(this.is_negative != that.is_negative){
      result {uvalue + that.uvalue};
      result.is_negative = this.is_negative;
   }else{
      if(this.is_negative){
         if(this.uvalue.size() > that.uvalue.size()){
            result {that.uvalue - uvalue};
         }else if(that.uvalue.size() > this.uvalue.size()){
            result {uvalue - that.uvalue};
         }else{
            if(is_larger(that)){
               result {uvalue - that.uvalue};
            }else{
               result {that.uvalue - uvalue}; 
            }
         }
         if(result.size() == 0){
            result.is_negative = false;
         }else{
            result.is_negative = true;
         }
      }else{
         if(this.uvalue.size() > that.uvalue.size(){
            result {uvalue - that.uvalue};        
         }else if(that.uvalue.size() > this.uvalue.size()){
            result {that.uvalue - uvalue};
         }else{
            if(is_larger(that)){
               result {that.uvalue - uvalue};
            }else{
               result {uvalue - that.uvalue};
            }
         }
         result.is_negative = false;
      }
   }
   ubigint result {uvalue - that.uvalue};
   return result;
}

bigint bigint::operator* (const bigint& that) const {
   bigint result {uvalue * that.uvalue};
   return result;
}

bigint bigint::operator/ (const bigint& that) const {
   bigint result {uvalue / that.uvalue};
   return result;
}

bigint bigint::operator% (const bigint& that) const {
   bigint result {uvalue % that.uvalue};
   return result;
}

bool bigint::operator== (const bigint& that) const {
   return is_negative == that.is_negative and uvalue == that.uvalue;
}

bool bigint::operator< (const bigint& that) const {
   if (is_negative != that.is_negative) return is_negative;
   return is_negative ? uvalue > that.uvalue
                      : uvalue < that.uvalue;
}

//returns true if that is larger than this value
//returns false if this is larger than that value
bool bigint::is_larger(const bigint& that) const {
   int vec_size = this.uvalue.size() - 1;
   for(int i = vec_size; i >= 0; i--){
      if(uvalue[i] != that.uvalue[i]){
         return that.uvalue[i] > uvalue[i];
      }
   }
   return false;
}


void bigint::print() const {
   DEBUGF ('p', this << " -> " << *this);
   if (is_negative) cout << "-";
   uvalue.print();
}

ostream& operator<< (ostream& out, const bigint& that) {
   return out << "bigint(" << (that.is_negative ? "-" : "+")
              << "," << that.uvalue << ")";
}


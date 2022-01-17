// $Id: bigint.cpp,v 1.2 2021-12-28 14:11:26-08 - - $

#include <cstdlib>
#include <exception>
#include <stack>
#include <stdexcept>
#include <vector>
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
   bigint result;

   //Signs are the same
   if(this->is_negative == that.is_negative) {
       result.uvalue = uvalue + that.uvalue;
       result.is_negative = this->is_negative;
   //Signs are different
   }else{
       //This is negative, that is positive
       if(this->is_negative && that.is_negative == false){
          result.uvalue = that.uvalue - uvalue;
          result.is_negative = that.is_negative;
       //That is negative, this is positive
       }else{     
          result.uvalue = uvalue - that.uvalue;
          result.is_negative = this->is_negative;
       }
   }
   return result;
}

bigint bigint::operator- (const bigint& that) const {
   bigint result;
   //Signs are different
   if(this->is_negative != that.is_negative){   // CHECK!
      result.uvalue = uvalue + that.uvalue;
      result.is_negative = this->is_negative;
   //Signs are same
   }else{
      //Both are positive
      if(this->is_negative == false && that.is_negative == false){
         //This size > that size
         //Left is larger
         //Right is smaller
         if(that.uvalue < this->uvalue){
            result.uvalue = uvalue - that.uvalue;
            result.is_negative = this->is_negative;
         // That size > this size
         }else if(this->uvalue < that.uvalue){
            result.uvalue = that.uvalue - uvalue;
            result.is_negative = that.is_negative;
         //This size == that size
         }else{
            result.uvalue = that.uvalue - uvalue;
            result.is_negative = false;
         }
      //Both are negative
      }else{
         // This size > that size
         if(that.uvalue < this->uvalue){
            result.uvalue = uvalue - that.uvalue;
            result.is_negative = this->is_negative; 
         // That size > this size       
         }else if(this->uvalue < that.uvalue){
            result.uvalue = that.uvalue - uvalue;
            result.is_negative = that.is_negative;
         // This size == that size
         }else{
            result.uvalue = that.uvalue - uvalue;
            result.is_negative = false;
         }
      }
   }
   return result;
}

bigint bigint::operator* (const bigint& that) const {
   bigint result;
   result.uvalue = uvalue * that.uvalue;
   if(this->is_negative || that.is_negative){
      result.is_negative = true;
   }else{
      result.is_negative = false;
   }
   return result;
}

bigint bigint::operator/ (const bigint& that) const {
   bigint result;
   result.uvalue = uvalue / that.uvalue;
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

   //Both negative
   if(is_negative && that.is_negative) {
      return !(uvalue < that.uvalue);
   } else { // Both positive
      return uvalue < that.uvalue;
   }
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

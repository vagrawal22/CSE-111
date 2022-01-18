// -- Vani Agrawal (vagrawa3@ucsc.edu)
// -- Pamela Cheema (pacheema@ucsc.edu)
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
   bigint result; // Stores result of sum

   //Signs are the same
   //If signs are the same, result sign = sign of either value
   if(this->is_negative == that.is_negative) {
       result.uvalue = uvalue + that.uvalue;
       result.is_negative = this->is_negative;
   //Signs are different
   //If signs are different, result sign = sign of larger value
   //Result = positive value - negative value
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
   bigint result; //Stores result of difference

   //Signs are different
   //If signs are different, result sign = sign of left number
   if(this->is_negative != that.is_negative){
      result.uvalue = uvalue + that.uvalue;
      result.is_negative = this->is_negative;
   //Signs are same
   //If signs are same, result sign = sign of left number if larger
   //Otherwise, result sign = opposite of right number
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
            result.is_negative = !(that.is_negative);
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
            result.is_negative = !(this->is_negative);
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
   bigint result; //Stores result of product
   result.uvalue = uvalue * that.uvalue; 
   //If either number is negative, result sign = negative
   //Else, result sign = positive
   if(this->is_negative != that.is_negative){
      result.is_negative = true;
   }else{
      result.is_negative = false;
   }
   //If result = 0, result sign = positive
   if(result.uvalue == 0) result.is_negative = false;
   return result;
}

bigint bigint::operator/ (const bigint& that) const {
   bigint result; //Stores result of quotient
   result.uvalue = uvalue / that.uvalue;  
   //If either number is negative, result sign = negative
   //Else, result sign = positive
   if(this->is_negative != that.is_negative) {
      result.is_negative = true;
   } else {
      result.is_negative = false;
   }
   //If result = 0, result sign = positive
   if(result.uvalue == 0) result.is_negative = false;
   return result;
}

bigint bigint::operator% (const bigint& that) const {
   bigint result; //Stores result of remainder
   result.uvalue = uvalue % that.uvalue;
   //If either number is negative, result sign = negative
   //Else, result sign = positive
   if(this->is_negative || that.is_negative) {
      result.is_negative = true;
   } else {
      result.is_negative = false;
   }
   //If result = 0, result sign = positive
   if(result.uvalue == 0) result.is_negative = false; 
   return result;
}

bool bigint::operator== (const bigint& that) const {
   //Returns true if signs are the same
   //Returns false if signs are different
   return is_negative == that.is_negative and uvalue == that.uvalue;
}

//Returns true if this < that
//Returns false if that < this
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

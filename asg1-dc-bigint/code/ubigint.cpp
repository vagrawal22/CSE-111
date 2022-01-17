// $Id: ubigint.cpp,v 1.3 2022-01-11 12:06:50-08 - - $

#include <cctype>
#include <cstdlib>
#include <exception>
#include <stack>
#include <stdexcept>
#include <string>
using namespace std;

#include "debug.h"
#include "ubigint.h"

ubigint::ubigint (unsigned long that): uvalue() {
 //  DEBUGF ('~', this << " -> " << uvalue)
   string result = to_string(that);
   for(reverse_iterator r = result.rbegin(); r != result.rend(); ++r){
      uvalue.push_back(*r - '0');
   }
   while(uvalue.size() > 0 and uvalue.back() == 0) uvalue.pop_back(); 
}

ubigint::ubigint (const string& that): uvalue(0) {
  // DEBUGF ('~', "that = \"" << that << "\"");
   for (char digit: that) {
      if (not isdigit (digit)) {
         throw invalid_argument ("ubigint::ubigint(" + that + ")");
      }
   }
   for(reverse_iterator r = that.rbegin(); r != that.rend(); ++r){
      uvalue.push_back(*r - '0');
   }
   while(uvalue.size() > 0 and uvalue.back() == 0) uvalue.pop_back();
}

ubigint ubigint::operator+ (const ubigint& that) const {
   ubigint result;
   int carry = 0;
   // This > That
   if(this->uvalue.size() > that.uvalue.size()) {
      for(uint8_t i = 0; i < this->uvalue.size(); i++) {
         int sum = 0;
         // If shorter vector is at the end
         if(i >= that.uvalue.size()) {
            sum = this->uvalue.at(i) + carry;
         } else {
            sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         }
         carry = sum/10;
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         } else {
            result.uvalue.push_back(sum % 10);
         }
      }
      result.uvalue.push_back(carry);
   // That > This
   } else if (this->uvalue.size() < that.uvalue.size()) {
      for(uint8_t i = 0; i < that.uvalue.size(); i++) {
         int sum = 0;
         // If shorter vector is at the end
         if( i >= this->uvalue.size()) {
            sum = that.uvalue.at(i) + carry;
         } else {
            sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         }
         carry = sum/10;
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         } else {
            result.uvalue.push_back(sum % 10);
         }
           
      }
      result.uvalue.push_back(carry);
   } else { // Sizes are the same
      for(uint8_t i = 0; i < this->uvalue.size(); i++) {
         int sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         carry = sum/10;
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         } else {
            result.uvalue.push_back(sum % 10);
         }
      }
      result.uvalue.push_back(carry);
   }
   //DEBUGF ('u', *this << "+" << that);
   //ubigint result (uvalue + that.uvalue);
   //DEBUGF ('u', result);
   while(result.uvalue.size() > 0 and result.uvalue.back() == 0) {
      result.uvalue.pop_back();
   }
   return result;
}

ubigint ubigint::operator- (const ubigint& that) const {
   ubigint result;
   if (*this < that) throw domain_error ("ubigint::operator-(a<b)");

   // This > That
   if(this->uvalue.size() > that.uvalue.size()) {
      int borrow = 0;
      for(uint8_t i = 0; i < this->uvalue.size(); i++) {
         int diff = 0;
         if( i >= that.uvalue.size()) {
            diff = this->uvalue.at(i) + borrow;
         } else {
            diff = this->uvalue.at(i) - that.uvalue.at(i) + borrow;
         }
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   // That > This
   } else if (that.uvalue.size() > this->uvalue.size()) {
      int borrow = 0;
      for(uint8_t i = 0; i < that.uvalue.size(); i++) {
         int diff = 0;
         if( i >= this->uvalue.size()) {
            diff = that.uvalue.at(i) + borrow;
         } else {
            diff = that.uvalue.at(i) - this->uvalue.at(i) + borrow;
         }
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   } else { // That == This
      int borrow = 0;
      for(uint8_t i = 0; i < this->uvalue.size(); i++) {
         int diff = 0;
         diff = that.uvalue.at(i) - this->uvalue.at(i) + borrow;
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);        
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   }
   while(result.uvalue.size() > 0 and result.uvalue.back() == 0) {
      result.uvalue.pop_back();
   }
   return result;
}

ubigint ubigint::operator* (const ubigint& that) const {
   ubigint result;   
  
   for(uint8_t i = 0; i < this->uvalue.size()
                   + that.uvalue.size(); i++){
      result.uvalue.push_back(0);
   }
   
   for(uint8_t i = 0; i < this->uvalue.size(); i++){
      int carry = 0;
      for(uint8_t j = 0; j < that.uvalue.size(); j++){
         int digit = result.uvalue.at(i + j) + this->uvalue.at(i)
                                      * that.uvalue.at(j) + carry;
         result.uvalue.at(i + j) = digit % 10;
         carry = digit / 10;
      }
      result.uvalue.at(i + that.uvalue.size()) = carry;
   }
   while(result.uvalue.size() > 0 && result.uvalue.back() == 0){
      result.uvalue.pop_back();
   }
   
   return result;
}

void ubigint::multiply_by_2() {

   int carry = 0;
   
   for(uint8_t i = 0; i < this->uvalue.size(); i++){
      int product = 0;
      product = ( this->uvalue.at(i) * 2) + carry ;
      carry = product / 10;
      if(product <= 9){
         this->uvalue.at(i) = product;
      }else{
         this->uvalue.at(i) = product % 10;
      }     
   }
   if(carry == 1){
      this->uvalue.push_back(carry);
   }
}

void ubigint::divide_by_2() { 

   for(uint8_t i = 0; i < this->uvalue.size() - 1; i++){
      this->uvalue.at(i) /= 2;
      if(this->uvalue.at(i + 1) % 2 != 0){
         this->uvalue.at(i) += 5;
      }
   }
   this->uvalue.at(this->uvalue.size() - 1) /= 2;
   
   while(this->uvalue.size() > 0 && this->uvalue.back() == 0){
      this->uvalue.pop_back();
   }
}


struct quo_rem { ubigint quotient; ubigint remainder; };
quo_rem udivide (const ubigint& dividend, const ubigint& divisor_) {
   // NOTE: udivide is a non-member function.
   ubigint divisor {divisor_};
   ubigint zero {0};
   if (divisor == zero) throw domain_error ("udivide by zero");
   ubigint power_of_2 {1}; 
   ubigint quotient {0};
   ubigint remainder {dividend}; // left operand, dividend
   while (divisor < remainder) {
      divisor.multiply_by_2();
      power_of_2.multiply_by_2();
      cout << "divisor: " << divisor << endl;
      cout << "power_of_2: " << power_of_2 << endl;
      cout << endl;
   }
   cout << endl; 
   while (power_of_2 > zero) { 
      //cout << "quotient: " << quotient << endl;
      //cout << "remainder: " << remainder << endl;
      if (divisor <= remainder) {
         remainder = remainder - divisor;
         quotient = quotient + power_of_2;
      }
      divisor.divide_by_2();
      power_of_2.divide_by_2();
      cout << "divisor: " << divisor << endl;
      cout << "power_of_2: " << power_of_2 << endl;
      cout << "quotient: " << quotient << endl;
      cout << "remainder: " << remainder << endl;
      cout << endl;
   }
   //cout << "quotient: " << quotient << endl;
   //cout << "remainder: " << remainder << endl;
   DEBUGF ('/', "quotient = " << quotient);
   DEBUGF ('/', "remainder = " << remainder);
   return {.quotient = quotient, .remainder = remainder};
}

ubigint ubigint::operator/ (const ubigint& that) const {
   return udivide (*this, that).quotient;
}

ubigint ubigint::operator% (const ubigint& that) const {
   return udivide (*this, that).remainder;
}

bool ubigint::operator== (const ubigint& that) const {
   if(uvalue.size() != that.uvalue.size()) return false;
   for(uint8_t i = 0; i < uvalue.size(); i++) {
      if(uvalue.at(i) != that.uvalue.at(i)) return false;
   }   

   return true;
}

//Return true if this < that
//Return false if that < this
bool ubigint::operator< (const ubigint& that) const {
   if(uvalue == that.uvalue) return false;
   if(that.uvalue.size() > uvalue.size()){
       return true;
   }
   if(uvalue.size() > that.uvalue.size()){
       return false;
   }
   for(int8_t i = uvalue.size()-1; i >= 0; i--) {
       if(uvalue.at(i) > that.uvalue.at(i)) return false;
   }
   return true;
}


void ubigint::print() const {
   DEBUGF ('p', this << " -> " << *this);
   int counter = 0;
   for(int i = this->uvalue.size() - 1; i >= 0; i--){
      cout << to_string(this->uvalue.at(i));
      counter++;
      if(counter == 69){
         cout << "\\" << endl;
         counter = 0;
      }
   } 
}



ostream& operator<< (ostream& out, const ubigint& that) { 
   
   string result;
   for(int8_t i = that.uvalue.size() - 1; i >= 0; i--){
      result.append(to_string(that.uvalue.at(i)));
   }
   return out << "ubigint(" << result << ")"; 
}


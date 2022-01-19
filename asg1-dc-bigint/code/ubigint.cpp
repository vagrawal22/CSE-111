// -- Vani Agrawal (vagrawa3@ucsc.edu)
// -- Pamela Cheema (pacheema@ucsc.edu)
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
   //Converting "that" into a string
   //Storing each value from that into a vector
   string result = to_string(that);
   for(reverse_iterator r = result.rbegin(); r != result.rend(); ++r){
      uvalue.push_back(*r - '0');
   }
   //Deleting high order zeros
   while(uvalue.size() > 0 and uvalue.back() == 0) uvalue.pop_back(); 
}

ubigint::ubigint (const string& that): uvalue(0) {
  // DEBUGF ('~', "that = \"" << that << "\"");
   for (char digit: that) {
      if (not isdigit (digit)) {
         throw invalid_argument ("ubigint::ubigint(" + that + ")");
      }
   }
   //Storing each value from that into a vector
   //Number is stored backwards from low order to high order
   for(reverse_iterator r = that.rbegin(); r != that.rend(); ++r){
      uvalue.push_back(*r - '0');
   }
   //Deleting high order zeros
   while(uvalue.size() > 0 and uvalue.back() == 0) uvalue.pop_back();
}

ubigint ubigint::operator+ (const ubigint& that) const {
   ubigint result; //Stores result of sum
   
   int carry = 0; //Carry variable

   // This > That
   if(this->uvalue.size() > that.uvalue.size()) {
      for(uint64_t i = 0; i < this->uvalue.size(); i++) {
         int sum = 0;
         // If shorter vector is at the end, then add 
         // last vector + carry
         if(i >= that.uvalue.size()) {
            sum = this->uvalue.at(i) + carry;
         // Else, add all vectors + carry
         } else {
            sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         }
         carry = sum/10;
         // If sum <= 9, push value onto result vector
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         // If sum > 9, push sum % 10 onto result vector
         } else {
            result.uvalue.push_back(sum % 10);
         }
      }
      result.uvalue.push_back(carry); // push carry at the end
   // That > This
   } else if (this->uvalue.size() < that.uvalue.size()) {
      for(uint64_t i = 0; i < that.uvalue.size(); i++) {
         int sum = 0;
         // If shorter vector is at the end, then only
         // add "this" digit value and carry to the sum
         if( i >= this->uvalue.size()) {
            sum = that.uvalue.at(i) + carry;
         //Else, add all vectors + carry
         } else {
            sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         }
         carry = sum/10;
         //If sum <= 9, push value onto result vector
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         //If sum > 9, push sum % 10 onto result vector
         } else {
            result.uvalue.push_back(sum % 10);
         }
           
      }
      //Push carry onto result vector
      result.uvalue.push_back(carry);
   } else { // Sizes are the same
      for(uint64_t i = 0; i < this->uvalue.size(); i++) {
         //Add "this" and "that" digit values and carry to sum
         int sum = this->uvalue.at(i) + that.uvalue.at(i) + carry;
         carry = sum/10;
         //If sum <= 9, push sum onto result vector
         if(sum <= 9) {
            result.uvalue.push_back(sum);
         //If sum > 9, push sum % 10 onto result vector
         } else {
            result.uvalue.push_back(sum % 10);
         }
      }
      //Push carry onto the result vector
      result.uvalue.push_back(carry);
   }
   //DEBUGF ('u', *this << "+" << that);
   //ubigint result (uvalue + that.uvalue);
   //DEBUGF ('u', result);
   //Delete high order zeros
   while(result.uvalue.size() > 0 and result.uvalue.back() == 0) {
      result.uvalue.pop_back();
   }
   return result;
}

ubigint ubigint::operator- (const ubigint& that) const {
   ubigint result; //stores result of difference 

   if (*this < that) throw domain_error ("ubigint::operator-(a<b)");

   // This > That
   if(this->uvalue.size() > that.uvalue.size()) {
      int borrow = 0;
      for(uint64_t i = 0; i < this->uvalue.size(); i++) {
         int diff = 0;
         //If reach end of the shorter vector, then only
         //add "this" digit value and borrow to the diff
         if( i >= that.uvalue.size()) {
            diff = this->uvalue.at(i) + borrow;
         //Else, add "this" - "that" digit value + borrow
         //to diff
         } else {
            diff = this->uvalue.at(i) - that.uvalue.at(i) + borrow;
         }
         //If diff < 0, then set borrow to -1 and add 10 to diff
         //and push value to result vector
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);
         //Else, reset borrow to 0, and push diff to result vector
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   // That > This
   } else if (that.uvalue.size() > this->uvalue.size()) {
      int borrow = 0;
      for(uint64_t i = 0; i < that.uvalue.size(); i++) {
         int diff = 0;
         //If reach end of shorter vector, then only add
         //"that" digit value and borrow to diff
         if( i >= this->uvalue.size()) {
            diff = that.uvalue.at(i) + borrow;
         //Else, add "that" - "this" digit value + borrow
         //to diff
         } else {
            diff = that.uvalue.at(i) - this->uvalue.at(i) + borrow;
         }
         //If diff < 0, then set borrow to -1, and add 10 to diff
         //and push value onto result vector
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);
         //else, reset borrow to 0, and push diff onto result vector
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   } else { // That == This
      int borrow = 0;
      for(uint64_t i = 0; i < this->uvalue.size(); i++) {
         int diff = 0;
         //Add "this" - "that" digit value + carry to diff
         diff = this->uvalue.at(i) - that.uvalue.at(i) + borrow;
         //If diff < 0, then set borrow to -1 and add 10 to diff
         //and push value onto result vector
         if(diff < 0) {
            borrow = -1;
            result.uvalue.push_back(diff + 10);
         //else, reset borrow to 0, and push diff onto result
         //vector        
         } else {
            borrow = 0;
            result.uvalue.push_back(diff);
         }
      }
   }
   //Delete high order zeros
   while(result.uvalue.size() > 0 and result.uvalue.back() == 0) {
      result.uvalue.pop_back();
   }
   return result;
}

ubigint ubigint::operator* (const ubigint& that) const {
   ubigint result; //store product of vectors   
   
   //Allocate and zero values for result vector
   for(uint64_t i = 0; i < this->uvalue.size()
                   + that.uvalue.size(); i++){
      result.uvalue.push_back(0);
   }
   
   //iterate through "this" digits
   for(uint64_t i = 0; i < this->uvalue.size(); i++){
      int carry = 0;
      //iterate through "that" digits
      for(uint16_t j = 0; j < that.uvalue.size(); j++){
         //Set new digit as the value of result at index i + j
         //added to the product of "this" at value i and "that"
         //at value j plus carry
         int digit = result.uvalue.at(i + j) + this->uvalue.at(i)
                                      * that.uvalue.at(j) + carry;
         //Set value of result vector at index i + j to digit % 10
         result.uvalue.at(i + j) = digit % 10;
         //Compute carry as digit / 10
         carry = digit / 10;
      }
      //Set index of result at "that" size + i to carry
      result.uvalue.at(i + that.uvalue.size()) = carry;
   }
   //Delete high order zeros
   while(result.uvalue.size() > 0 && result.uvalue.back() == 0){
      result.uvalue.pop_back();
   }
   
   return result;
}

void ubigint::multiply_by_2() {

   int carry = 0;
   
   for(uint64_t i = 0; i < this->uvalue.size(); i++){
      int product = 0;
      //Add ("this" digit value * 2) plus carry to product
      product = ( this->uvalue.at(i) * 2) + carry;
      //Set carry to product / 10
      carry = product / 10;
      //If product <= 9, then set the value of the vector
      //at index i to the product
      if(product <= 9){
         this->uvalue.at(i) = product;
      //If product > 9, then set the value of the vector
      //at index i to the product % 10
      }else{
         this->uvalue.at(i) = product % 10;
      }     
   }
   //If carry == 1, push carry onto vector
   if(carry == 1){
      this->uvalue.push_back(carry);
   }
}

void ubigint::divide_by_2() { 

   for(uint64_t i = 0; i < this->uvalue.size() - 1; i++){
      //Set the value of the vector at index i to the 
      //current value / 2
      this->uvalue.at(i) /= 2;
      //If the value at the next index is odd, then add 5
      //to the value at the current index
      if(this->uvalue.at(i + 1) % 2 != 0){
         this->uvalue.at(i) += 5;
      }
   }
   //set the last index to the its value / 2
   this->uvalue.at(this->uvalue.size() - 1) /= 2;
   //Delete high order zeros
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
   }
    
   while (power_of_2 > zero) { 
      if (divisor <= remainder) {
         remainder = remainder - divisor;
         quotient = quotient + power_of_2;
      }
      divisor.divide_by_2();
      power_of_2.divide_by_2();
   }
 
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
   //If the vectors have different sizes, return false
   if(uvalue.size() != that.uvalue.size()) return false;
   //Iterate through digits of each vector
   for(uint64_t i = 0; i < uvalue.size(); i++) {
      //If the digits at the current index are not the same
      //return false
      if(uvalue.at(i) != that.uvalue.at(i)) return false;
   }   

   return true;
}

//Return true if this < that
//Return false if that < this
bool ubigint::operator< (const ubigint& that) const {

   // Exact same number, so return false
   if(uvalue == that.uvalue) return false;
   if(that.uvalue.size() > uvalue.size()){ // That > This
       return true;
   }
   if(uvalue.size() > that.uvalue.size()){ // This > That
       return false;
   }
   // Both sizes are the same 
   for(int64_t i = uvalue.size()-1; i >= 0; i--) {
       //If "this" digit is greater than "that" digit at
       //index i, return false
       if(uvalue.at(i) > that.uvalue.at(i)) return false;
       //If "this" digit is less than "that" digit at 
       //index i, return true
       if(uvalue.at(i) < that.uvalue.at(i)) return true;
   }
   return false;
}


void ubigint::print() const {
   DEBUGF ('p', this << " -> " << *this);
   int counter = 0;
   for(int i = this->uvalue.size() - 1; i >= 0; i--){
      //Print digit at index i
      cout << to_string(this->uvalue.at(i));
      //Increment char counter
      counter++;
      //If counter == 69, wrap around output with \ and
      //reset counter
      if(counter == 69){
         cout << "\\" << endl;
         counter = 0;
      }
   } 
}



ostream& operator<< (ostream& out, const ubigint& that) { 
   
   string result; //stores string value of vector
   //Iterate vector from high order to low order
   for(int64_t i = that.uvalue.size() - 1; i >= 0; i--){
      //Append current digit to result string
      result.append(to_string(that.uvalue.at(i)));
   }
   return out << "ubigint(" << result << ")"; 
}


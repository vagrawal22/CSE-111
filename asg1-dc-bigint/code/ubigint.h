// $Id: ubigint.h,v 1.3 2022-01-11 12:06:50-08 - - $

#ifndef UBIGINT_H
#define UBIGINT_H

#include <exception>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>
#include <cstdint>
using namespace std;

#include "debug.h"
#include "relops.h"

class ubigint {
   friend ostream& operator<< (ostream&, const ubigint&);
   private:
 //     using ubigvalue_t = unsigned long;
      using ubigvalue_t = vector<uint8_t>;
      ubigvalue_t uvalue {};
   public:
      void multiply_by_2();
      void divide_by_2();

      ubigint() = default; // Need default ctor as well.
      ubigint (unsigned long);
      ubigint (const string&);

      ubigint operator+ (const ubigint&) const;
      ubigint operator- (const ubigint&) const;
      ubigint operator* (const ubigint&) const;
      ubigint operator/ (const ubigint&) const;
      ubigint operator% (const ubigint&) const;
      void delete_leading_zeroes (ubigvalue_t&); 

      bool operator== (const ubigint&) const;
      bool operator<  (const ubigint&) const;

      void print() const;
};

#endif


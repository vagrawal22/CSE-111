// $Id: bigint.h,v 1.4 2022-01-10 14:19:00-08 - - $

#ifndef BIGINT_H
#define BIGINT_H

#include <exception>
#include <iostream>
#include <limits>
#include <utility>
using namespace std;
using namespace std::rel_ops;

#include "debug.h"
#include "ubigint.h"

class bigint {
   friend ostream& operator<< (ostream&, const bigint&);
   private:
      ubigint uvalue {};
      bool is_negative {false};
   public:

      bigint() = default; // Needed or will be suppressed.
      bigint (long);
      bigint (const ubigint&, bool is_negative = false);
      explicit bigint (const string&);

      bigint operator+() const;
      bigint operator-() const;

      bigint operator+ (const bigint&) const;
      bigint operator- (const bigint&) const;
      bigint operator* (const bigint&) const;
      bigint operator/ (const bigint&) const;
      bigint operator% (const bigint&) const;

      bool operator== (const bigint&) const;
      bool operator<  (const bigint&) const;

      void print() const;
};

#endif


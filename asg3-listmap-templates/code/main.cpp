// -- Vani Agrawal vagrawa3@ucsc.edu
// -- Pamela Cheema pacheema@ucsc.edu
// $Id: main.cpp,v 1.13 2021-02-01 18:58:18-08 - - $

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <unistd.h>
#include <regex>
#include <fstream>
using namespace std;

#include "listmap.h"
#include "xpair.h"
#include "util.h"

using str_str_map = listmap<string,string>;
using str_str_pair = str_str_map::value_type;

void scan_options (int argc, char** argv) {
   opterr = 0;
   for (;;) {
      int option = getopt (argc, argv, "@:");
      if (option == EOF) break;
      switch (option) {
         case '@':
            debugflags::setflags (optarg);
            break;
         default:
            complain() << "-" << char (optopt) << ": invalid option"
                       << endl;
            break;
      }
   }
}

str_str_map test; // map
regex comment_regex {R"(^\s*(#.*)?$)"}; // comment regex
// key value regex
regex key_value_pair_regex {R"(^\s*(.*?)\s*=\s*(.*?)\s*$)"};
// key regex
regex trimmed_regex {R"(^\s*([^=]+?)\s*$)"};

void process_args(istream& infile, string filename) {
   string line; // input line
   int line_count = 0; // input line count
   for(;;){
      getline(infile, line); // iterate through file and get line
      if(infile.eof()){ // exit if end of file
         break;
      }
      line_count++; // increment line count
      cout << filename << ": " << line_count << ": " << line << endl;
      smatch result;
      if(regex_search(line, result, comment_regex)){
         // if comment (#), ignore
         continue;
      }else if(regex_search(line, result, key_value_pair_regex)){
         // get key and/or value based on input
         string key = result[1];
         string value = result[2];
         str_str_pair pair (key, value);
         if(key.compare("") != 0  && value.compare("") == 0){
            // if key and no value, delete pair with key
            str_str_map::iterator itor = test.find(pair.first);
            if(itor != test.end()){
               test.erase(itor);
            }
         } else if(key.compare("") != 0 && value.compare("") != 0) {
            // if key and value, insert pair
            test.insert(pair);
            cout << pair.first << " = " << pair.second << endl;
         } else if(key.compare("") == 0 && value.compare("") == 0) {
            // if no key and no value, print map
            for (str_str_map::iterator itor = test.begin();
               itor != test.end(); ++itor) {
               cout << itor->first << " = " << itor->second << endl;
            }
         } else if(key.compare("") == 0 && value.compare("") != 0) {
            // if value and no key, print pairs with value
            for (str_str_map::iterator itor = test.begin();
               itor != test.end(); ++itor) {
               if(itor->second.compare(value) == 0) {
                  cout << itor->first << " = " 
                         << itor->second << endl;
               }
            }
         }
      } else if(regex_search(line, result, trimmed_regex)) {
         // if just key, print all pairs with key
         string key = result[1];
         str_str_map::iterator itor = test.find(key);
         if(itor == test.end()){ // print error if key not in map
            cout << key << ": key not found" << endl;
         } else {
            cout << itor->first << " = " << itor->second << endl;
         }
      }
   }
}

int main (int argc, char** argv) {
   sys_info::execname (argv[0]);
   scan_options (argc, argv);
   
   string progname (basename (argv[0])); // execname
   int status = 0; // exit status
   
   if(argc == 1){ // no arguments
      process_args(cin, "-"); // stdin
   } else { // multiple arguments
      // loop through arguments
      for (char** argp = &argv[optind]; argp != &argv[argc]; ++argp){
         string arg_name = *argp;
         if(arg_name.compare("-") != 0) { // File input
            ifstream infile (arg_name); // open file
            if(infile.fail()) { // return error if file not there
               status = 1;
               cerr << progname << ": " << arg_name << ": " 
                 << strerror(errno) << endl;
            } else { // file is there
               process_args(infile, arg_name);
               infile.close();
            }
         } else { // stdin
            process_args(cin, "-");
         }
      }
   }
   test.~listmap(); // destroy map

   return status; // return exit status
}


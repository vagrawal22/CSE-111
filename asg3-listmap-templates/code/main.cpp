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

str_str_map test;
regex comment_regex {R"(^s(#.*)?$)"};
regex key_value_pair_regex {R"(^\s*(.*?)\s*=\s*(.*?)\s*$)"};
regex trimmed_regex {R"(^\s*([^=]+?)\s*$)"};

void process_args(istream& infile) {
   string line;
   for(;;){
      getline(infile, line);
      if(infile.eof()){
         break;
      }
      smatch result;
      if(regex_search(line, result, comment_regex)){
         continue;
      }else if(regex_search(line, result, key_value_pair_regex)){
         string key = result[1];
         string value = result[2];
         str_str_pair pair (key, value);
         if(key.compare("") != 0  && value.compare("") == 0){
            str_str_map::iterator itor = test.find(pair.first);
            if(itor != test.end()){
               test.erase(itor);
            }
         } else if(key.compare("") != 0 && value.compare("") != 0) {
            test.insert(pair);
            cout << pair.first << " = " << pair.second << endl;
         } else if(key.compare("") == 0 && value.compare("") == 0) {
            for (str_str_map::iterator itor = test.begin();
               itor != test.end(); ++itor) {
               cout << itor->first << " = " << itor->second << endl;
            }
         } else if(key.compare("") == 0 && value.compare("") != 0) {
            for (str_str_map::iterator itor = test.begin();
               itor != test.end(); ++itor) {
               if(itor->second.compare(value) == 0) {
                  cout << itor->first << " = " << itor->second << endl;
               }
            }
         }
      } else if(regex_search(line, result, trimmed_regex)) {
         string key = result[1];
         str_str_map::iterator itor = test.find(key);
         if(itor == test.end()){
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
   
   string progname (basename (argv[0]));
   /**regex comment_regex {R"(^s(#.*)?$)"};
   regex key_value_pair_regex {R"(^\s*(.*?)\s*=\s*(.*?)\s*$)"};
   regex trimmed_regex {R"(^\s*([^=]+?)\s*$)"};**/
   int status = 0;
   
   if(argc == 1){
      process_args(cin);
   } else {
      for (char** argp = &argv[optind]; argp != &argv[argc]; ++argp){
         string arg_name = *argp;
         if(arg_name.compare("-") != 0) { // File input
            ifstream infile (arg_name);
            if(infile.fail()) {
               status = 1;
               cerr << progname << ": " << arg_name << ": " 
                 << strerror(errno) << endl;
            } else {
               process_args(infile);
               infile.close();
            }
         } else { // Stdin
            process_args(cin);
         }
      }
   }

   /**
   cout << test.empty() << endl;
   for (str_str_map::iterator itor = test.begin();
        itor != test.end(); ++itor) {
      cout << "During iteration: " << *itor << endl;
   }
  
   if(test.find("apple") != test.end()){
      cout << "apple is in here" << endl;
   }

   str_str_map::iterator itor = test.begin();
   test.erase (itor);

   cout << "begin" << test.begin()->first << endl;
   **/
   return status;
}


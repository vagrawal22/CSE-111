// $Id: main.cpp,v 1.13 2021-02-01 18:58:18-08 - - $

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <unistd.h>
#include <regex>
#include <cstring>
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

int main (int argc, char** argv) {
   sys_info::execname (argv[0]);
   scan_options (argc, argv);
   
   regex comment_regex {R"(^s(#.*)?$)"};
   regex key_value_pair_regex {R"(^\s*(.*?)\s*=\s*(.*?)\s*$)"};
   regex trimmed_regex {R"(^\s*([^=]+?)\s*$)"};
   
   str_str_map test;

   if(argc == 1){
      string line;
      for(;;){
         getline(cin, line);
         if(cin.eof()){
            break;
         }
         smatch result;
         if(regex_search(line, result, comment_regex)){
            continue;
         }else if(regex_search(line, result, key_value_pair_regex)){
             char *l = strdup(line.c_str());
             char *token = strtok(l, "=");
             string key = token;
             token = strtok(NULL, "=");
             string value = token;
             str_str_pair pair (key, value);
             cout << "pair.first: " << pair.first << endl;
             if(key.compare("") != 0  && value.compare("") == 0){
                str_str_map::iterator itor = test.find(pair.first);
                if(itor != test.end()){
                   test.erase(itor);
                }
             }  
             //cout << key << " " << value <<  endl;  
         }
      }
   }

   //str_str_map test;
   cout << test << endl;
   for (char** argp = &argv[optind]; argp != &argv[argc]; ++argp) {
      str_str_pair pair (*argp, to_string<int> (argp - argv));
      cout << "Before insert: " << pair << endl;
      test.insert (pair);
   }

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

   cout << "EXIT_SUCCESS" << endl;
   return EXIT_SUCCESS;
}


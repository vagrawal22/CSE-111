// $Id: commands.cpp,v 1.26 2022-01-26 16:10:27-08 - - $

#include "commands.h"
#include "debug.h"
#include <iomanip>

const command_hash cmd_hash {
   {"cat"   , fn_cat   },
   {"cd"    , fn_cd    },
   {"echo"  , fn_echo  },
   {"exit"  , fn_exit  },
   {"ls"    , fn_ls    },
   {"lsr"   , fn_lsr   },
   {"make"  , fn_make  },
   {"mkdir" , fn_mkdir },
   {"prompt", fn_prompt},
   {"pwd"   , fn_pwd   },
   {"rm"    , fn_rm    },
   {"rmr"   , fn_rmr   },
};

command_fn find_command_fn (const string& cmd) {
   // Note: value_type is pair<const key_type, mapped_type>
   // So: iterator->first is key_type (string)
   // So: iterator->second is mapped_type (command_fn)
   DEBUGF ('c', "[" << cmd << "]");
   const auto result {cmd_hash.find (cmd)};
   if (result == cmd_hash.end()) {
      throw command_error (cmd + ": no such command");
   }
   return result->second;
}

command_error::command_error (const string& what):
            runtime_error (what) {
}

int exit_status_message() {
   int status {exec::status()};
   cout << exec::execname() << ": exit(" << status << ")" << endl;
   return status;
}


void fn_cat (inode_state& state, const wordvec& words) { 
   if(words.size() == 1) { // CHECK!
      throw command_error ("cat: No file or directory specified");
   }
   for(size_t index = 1; index < words.size(); index++) {
      string pathname = words.at(index);
      inode_ptr curr_dir;
      if(pathname[0] == '/'){
         curr_dir = state.get_root();
      }else{
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      wordvec data = split(pathname, "/");
      while(i < data.size()){
         if(!curr_dir->get_dirents().contains(data.at(i))){
            throw command_error("cat: " + pathname + 
                            ": No such file or directory");
         }
         inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))
                           ->second;
         curr_dir = ptr;
         if(curr_dir->get_file_type() == false && i != data.size() - 1){
            throw command_error("cat: "
                             + pathname + ": Not a directory");
         }
         i++;
      }
      if(curr_dir->get_file_type() == true && i != data.size() - 1){
         throw command_error("cat: " + pathname +
                                 ": Is a directory");
      }
      fn_echo(state, curr_dir->get_contents()->readfile());
   }
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_cd (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   if(words.size() == 1) {
      inode_ptr root = state.get_root();
      state.set_cwd(root);
      return;
   } else {
      string requested_path = words.at(1);
      if(requested_path[0] == '/' && requested_path.size() == 1) {
         inode_ptr root = state.get_root();
         state.set_cwd(root);
         return;
      }
      inode_ptr curr_dir;
      if(requested_path[0] == '/'){
         curr_dir = state.get_root();
      }else{
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      wordvec data = split(requested_path, "/");
      while(i < data.size()) {
         // Throw error if does not exist
         //cout << "Current cwd: " << curr_dir->get_inode_nr() << endl;
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error ("cd: " + requested_path +
                ": No such file or directory");
         }
         /**if(curr_dir->get_file_type() == false){
            throw command_error("cd: not a directory: "
                          + requested_path);
         }**/
         else{ // exists
            inode_ptr ptr = curr_dir->get_dirents().find
            (data.at(i))->second;
            curr_dir = ptr;  
         }
         if(curr_dir->get_file_type() == false){
            throw command_error("cd: not a directory: "
                             + requested_path);
         }
         i++;
      }
      if(curr_dir->get_file_type() == false){
         throw command_error("cd: not a directory: " 
                          + requested_path);
      }
      state.set_cwd(curr_dir);
   }
}

void fn_echo (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   cout << word_range (words.cbegin() + 1, words.cend()) << endl;
}

void fn_exit (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   if(words.size() > 1) {
      int stat = stoi(words.at(1));
      exec::status(stat);
   }
   inode_ptr root = state.get_root();
   directory_entries& dirents = root->get_dirents();
   if(dirents.size() == 2){
      dirents.clear();
   }else{
      for(auto d : dirents){
         wordvec data = {};
         //data.push_back("rmr");
         if(d.first.compare(".") != 0 && d.first.compare("..") != 0){
            if(d.second->get_file_type() == true){
               data.push_back("rmr");
               string new_dirname = "/" + d.first;
               data.push_back(new_dirname);
               fn_rmr(state, data);
            }
         }
      }
      dirents.clear();
   }
   // perform rmr on root
   throw ysh_exit();
}

void fn_ls (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   DEBUGS ('l', 
      auto dirents = state.get_root()->get_dirents();
      for (const auto& entry: dirents) {
         cerr << "\"" << entry.first << "\"->" << entry.second << endl;
      }
    );
    //string requested_path = words.at(1);
   if(words.size() == 1) { // If size = 1, print cwd // BASE
      //cout << "words at 1" << endl;
      inode_ptr cwd;
      cwd = state.get_cwd();
      directory_entries& dirents = cwd->get_dirents();
      cout << "/:" << endl;
      for (auto d: dirents) {
         inode_ptr d_ptr = d.second;
         cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
         if(d_ptr->get_file_type() == true) {
            cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' '; 
            cout << setw(2) << ' ' <<  d.first << "/" << endl;
         } else {
            cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' ';
            cout << setw(2) << ' ' << d.first << endl;
         }
      }
   } else { // print root
      string requested_path = words.at(1);
      //just root
      if(requested_path[0] == '/' && requested_path.size() == 1) { 
         inode_ptr root;
         root = state.get_root();
         directory_entries& dirents = root->get_dirents();
         cout << "/:" << endl;
         for (auto d: dirents) {
            inode_ptr d_ptr = d.second;
            cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
            if(d_ptr->get_file_type() == true) {
               cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' ';
               cout << setw(2) << ' ' << d.first << "/" << endl;
            } else {
               cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' ';
               cout << setw(2) << ' ' << d.first << endl;
            }
         }
      } else{
         // while loop
         //cout << "about to go into while loop" << endl;
         inode_ptr curr_dir;
         if(requested_path[0] == '/') {
            curr_dir = state.get_root();
         } else {
            curr_dir = state.get_cwd();
         }
         size_t i = 0;
         wordvec data = split(requested_path, "/");
         while(i < data.size()) {
            // Throw error if does not exist
            if(!curr_dir->get_dirents().contains(data.at(i))) {
               throw command_error ("ls: " + requested_path + 
               ": No such file or directory");
            }else{ 
               inode_ptr ptr = curr_dir->get_dirents().find
                                  (data.at(i))->second;
               curr_dir = ptr;
            }  
            if(curr_dir->get_file_type() == false && i != data.size() - 1){
               throw command_error("ls: "
               + requested_path + ": Not a directory");
            }
            i++;
         } 
         if(curr_dir->get_file_type() == false) {
            //cout << data.at(data.size()-1) << endl;
            cout << "/:" << endl;
            cout << setw(6) << to_string(curr_dir->get_inode_nr()) << ' ';
            cout << setw(6) << to_string(curr_dir->get_contents()->size()) << ' ';
            cout << setw(2) << ' ' << data.at(data.size()-1) << endl;
            return;
         }
         directory_entries& dirents = curr_dir->get_dirents();
         cout << requested_path <<":" << endl;
         for (auto d: dirents) {
            inode_ptr d_ptr = d.second;
            cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
            if(d_ptr->get_file_type() == true) {
               cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' ';
               cout << setw(2) << ' ' << d.first << "/" << endl;
            } else {
               cout << setw(6) << to_string(d_ptr->get_contents()->size()) << ' ';
               cout << setw(2) << ' ' << d.first << endl;
            }
         }
      }   
   }
}

static void rec_lsr(inode_state& state, inode_ptr& curr_dir) {
   int num_directories = 0;
   //state.set_cwd(curr_dir);
   directory_entries& dirents = curr_dir->get_dirents();
   inode_ptr path_dir = curr_dir;
   string total_path = "";
   while(path_dir != state.get_root()) {
      total_path = path_dir->get_inode_path() + total_path;
      inode_ptr ptr = path_dir->get_dirents().find("..")->second;
      path_dir = ptr;
   }
   if(curr_dir == state.get_root()) total_path += "/";
   cout<< total_path << ":" << endl;
   for(auto d: dirents) {
      inode_ptr d_ptr = d.second;
      cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
      if(d_ptr->get_file_type() == true) {
         num_directories++;
         cout << setw(6) << to_string(d_ptr->get_contents()->size())
               << ' ';
         cout << setw(2) << ' ' << d.first << "/" << endl;
      } else {
         cout << setw(6) << to_string(d_ptr->get_contents()->size())
              << ' ';
         cout << setw(2) << ' ' << d.first << endl;
      }
   }

   if(num_directories == 2) return;
   
   for(auto d: dirents) {
      inode_ptr d_ptr = d.second;
      if(d_ptr->get_file_type() == true) {
         if(d.first.compare(".") != 0 && d.first.compare("..") != 0) {
            rec_lsr(state, d_ptr);
         }
      }
   }
}

void fn_lsr (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   //Base case - does not contain another folder
   for(size_t index = 1; index < words.size(); index++) {
      string pathname = words.at(index);
      inode_ptr curr_dir;
      if(pathname[0] == '/') {
         curr_dir = state.get_root();
      } else {
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      wordvec data = split(pathname, "/");
      while (i < data.size()) {
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error("lsr: " + pathname +
            ": No such file or directory");
         }
         inode_ptr ptr = curr_dir->get_dirents().
                        find(data.at(i))->second;
         curr_dir = ptr;
         if(curr_dir->get_file_type() == false && i !=
            data.size() - 1) {
            throw command_error("lsr: " + pathname +
                  ": No such file or directory");
         }
         i++;
      }
      rec_lsr(state, curr_dir);
   }
}


void fn_make (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   string pathname = words.at(1); // Get the file name
   inode_ptr curr_dir; // Pointer to cwd
   if(pathname[0] == '/') {
      curr_dir = state.get_root();
   } else {
      curr_dir = state.get_cwd();
   }
   
   size_t i = 0;
   wordvec data = split(pathname, "/");
   while (i < data.size()-1) {
      //cout << data.at(i) << endl;
      if(!curr_dir->get_dirents().contains(data.at(i))) {
         throw command_error("make: " + pathname + 
             ": No such file or directory");
      }
      inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      i++;
   }
   //cout << curr_dir->get_inode_path() << endl;
   //Check to see if file already exists
   if(curr_dir->get_dirents().contains(data.at(data.size()-1))) {
      // File exists
      inode_ptr existing_file_ptr;
      existing_file_ptr = curr_dir->get_dirents().find(data.at(data.size()-1))->second;

      if(existing_file_ptr->get_file_type() == true) { // is a directory
         throw command_error ("make: Nothing to be done for '" 
                             + pathname + "'.");        
      } else {
         // Replace contents
         existing_file_ptr->get_contents()->writefile(words);
      }
   } else {
      // Making file and writing to it
      inode_ptr new_file = curr_dir->get_contents()->mkfile(data.at(data.size()-1));
      directory_entries& dirents = curr_dir->get_dirents();
      //cout << "word: " << data.at(data.size()-1) << endl;
      dirents.insert(dirent_type(data.at(data.size()-1), new_file));
      new_file->get_contents()->writefile(words);
   }
}

void fn_mkdir (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words); 
   string pathname = words.at(1);
   inode_ptr curr_dir;
   if(pathname[0] == '/') {
      curr_dir = state.get_root();
   } else {
      curr_dir = state.get_cwd();
   }  

   size_t i = 0;
   wordvec data = split(pathname, "/");
   while(i < data.size()-1) {
      if(!curr_dir->get_dirents().contains(data.at(i))) {
         throw command_error("mkdir: " + data.at(i) + 
                   ": No such file or directory");
      }
      inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      if(ptr->get_file_type() == false) {
         throw command_error("mkdir: " + data.at(i) +
                    ": Not a directory");
      }
      i++;
   }
   // Check to see if directory exists
   if(curr_dir->get_dirents().contains(data.at(data.size()-1))) {
      // Directory/file exists
      throw command_error("mkdir: " + pathname + ": File exists");
   }
   else {
      inode_ptr new_dir = curr_dir->get_contents()->
                mkdir(data.at(data.size()-1));
      directory_entries& dirents = curr_dir->get_dirents();
      dirents.insert(dirent_type(data.at(data.size()-1), new_dir));

      directory_entries& dir_dirents = new_dir->get_dirents();
      dir_dirents.insert(dirent_type(".", new_dir));
      dir_dirents.insert(dirent_type("..", curr_dir));
      new_dir->add_to_inode_path(data.at(data.size()-1));
   }
}

void fn_prompt (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   string result = "";
   int index = 0;
   for(string i: words) {
      if(index >= 1) {
         result += i;
         result += " ";
      }
      index++;
   }
   state.prompt(result);
}

void fn_pwd (inode_state& state, const wordvec& words) {
   inode_ptr curr_dir = state.get_cwd();
   if(curr_dir == state.get_root()){
      cout << "/";
   }
   if(words.size() > 1){
      throw command_error("pwd: too many arguments");
   }
   string total_path = "";
   while(curr_dir != state.get_root()){
      total_path = curr_dir->get_inode_path() + total_path;
      inode_ptr ptr = curr_dir->get_dirents().find("..")->second;
      curr_dir = ptr;
   }
   cout << total_path << endl;
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_rm (inode_state& state, const wordvec& words) {  
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   inode_ptr curr_dir;
   inode_ptr parent = nullptr;
   string path = words.at(1);
   if(path[0] == '/'){
      curr_dir = state.get_root();
   }else{
      curr_dir = state.get_cwd();
   }
   size_t i = 0;
   wordvec data = split(path, "/");
   while(i < data.size()){
      if(!curr_dir->get_dirents().contains(data.at(i))){
         throw command_error("rm: " + path
                     + ": No such file or directory");
      }
      parent = curr_dir;
      inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      i++;
   }
   if(curr_dir->get_file_type() == false){
      //free(curr_dir); // CHECK NEED TO FREE MEMORY
      string filename = data.at(data.size() - 1);
      //cout << "File name: " << filename << endl;
      //inode_ptr ptr = parent->get_dirents().find(filename)->second;
      //ptr->get_dirents().erase(filename);
      //~ptr;
      parent->get_dirents().erase(filename); 
   } else {
      string dirname = data.at(data.size() - 1);
      if(curr_dir->get_contents()->size() == 2) {
         curr_dir->get_contents()->remove(dirname);
         parent->get_dirents().erase(dirname);
      }else {
         throw command_error("rm: cannot remove '" + path + 
                     "': Is a directory");
      } 
   }
}

static void rec_rem(inode_state& state, inode_ptr curr_dir,
                                          inode_ptr parent, string name){
   directory_entries& dirents = curr_dir->get_dirents();
   for(auto d: dirents) {
      inode_ptr d_ptr = d.second;
      if(d_ptr->get_file_type() == false) {
         string filename = d.first;
         parent->get_dirents().erase(filename);        
      }else{
         string dirname = d.first;
         if(dirname.compare(".") != 0 && dirname.compare("..") != 0){
            rec_rem(state, d_ptr, curr_dir, dirname);
         }           
      }
   }
   curr_dir->get_contents()->remove(name);
   parent->get_dirents().erase(name);
   return;
}

void fn_rmr (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   for(size_t index = 1; index < words.size(); index++) {
      string pathname = words.at(index);
      inode_ptr parent = nullptr;
      inode_ptr curr_dir;
      if(pathname[0] == '/') {
         curr_dir = state.get_root();
      } else {
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      wordvec data = split(pathname, "/");
      while (i < data.size()) {
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error("rmr: " + pathname +
            ": No such file or directory");
         }
         parent = curr_dir;
         inode_ptr ptr = curr_dir->get_dirents().
                        find(data.at(i))->second;
         curr_dir = ptr;
         /**if(curr_dir->get_file_type() == false && i !=
            data.size() - 1) {
            throw command_error("lsr: " + pathname +
                  ": No such file or directory");
         }**/
         i++;
      }
      rec_rem(state, curr_dir, parent, data.at(data.size() - 1));
   }
}


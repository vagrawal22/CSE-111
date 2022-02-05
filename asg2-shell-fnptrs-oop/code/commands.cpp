// -- Vani Agrawal (vagrawa3@ucsc.edu)
// -- Pamela Cheema (pacheema@ucsc.edu)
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
   //if there are no files specified, then throw error 
   if(words.size() == 1) {
      throw command_error ("cat: No file or directory specified");
   }
   //loop through each file path specified to cat
   for(size_t index = 1; index < words.size(); index++) {
      //get current file path to cat
       string pathname = words.at(index);
      //if file path begins with '/', then set curr_dir inode_ptr to 
      //root, otherwise set to cwd
      inode_ptr curr_dir;
      if(pathname[0] == '/'){
         curr_dir = state.get_root();
      }else{
         curr_dir = state.get_cwd();
      }
      //traverse through the file path, until file to cat is found
      size_t i = 0;
      //split file pathname into a wordvec divided by "/"
      wordvec data = split(pathname, "/");
      //while the end of the specified path has not been reached,
      //continue to change directories
      while(i < data.size()){
         //if the next folder does not exist in the curr_dir list 
         //list of dirents, then throw error 
         if(!curr_dir->get_dirents().contains(data.at(i))){
            throw command_error("cat: " + pathname + 
                            ": No such file or directory");
         }
         //change curr_dir to next file in path
         inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))
                           ->second;
         curr_dir = ptr;
         //if next file is a plain file, then throw error
         if(curr_dir->get_file_type() == false && i != data.size() - 1){
            throw command_error("cat: "
                             + pathname + ": Not a directory");
         }
         i++;
      }
      //if file is not a plain file, throw error
      if(curr_dir->get_file_type() == true && i != data.size() - 1){
         throw command_error("cat: " + pathname +
                                 ": Is a directory");
      }
      //print contents of file
      fn_echo(state, curr_dir->get_contents()->readfile());
   }
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_cd (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   //if there is no directory paths specified, then set cwd to root
   if(words.size() == 1) {
      inode_ptr root = state.get_root();
      state.set_cwd(root);
      return;
   //traverse into specified directory path
   } else {
      //get name of requested directory path
      string requested_path = words.at(1);
      //if path name is only a '/', then set cwd to root
      if(requested_path[0] == '/' && requested_path.size() == 1) {
         inode_ptr root = state.get_root();
         state.set_cwd(root);
         return;
      }
      //if the path name begins with a '/', then start traversing from
      //root, else start from the cwd
      inode_ptr curr_dir;
      if(requested_path[0] == '/'){
         curr_dir = state.get_root();
      }else{
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      //split path name into a wordvec divided by "/"
      wordvec data = split(requested_path, "/");
      //while the end of the directory path is not reached, continue
      //to traverse
      while(i < data.size()) {
         // Throw error if file does not exist in cwd list of dirents
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error ("cd: " + requested_path +
                ": No such file or directory");
         }
         else{ // if file exist, go to next file
            inode_ptr ptr = curr_dir->get_dirents().find
            (data.at(i))->second;
            curr_dir = ptr;  
         }
         //if file is not a directory, throw error
         if(curr_dir->get_file_type() == false){
            throw command_error("cd: not a directory: "
                             + requested_path);
         }
         i++;
      }
      //if file is not a directory, throw error
      if(curr_dir->get_file_type() == false){
         throw command_error("cd: not a directory: " 
                          + requested_path);
      }
      //set cwd to folder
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
   //if there is a status specified, change exit status
   if(words.size() > 1) {
      int stat = stoi(words.at(1));
      exec::status(stat);
   }
   //delete everything starting from root
   inode_ptr root = state.get_root();
   directory_entries& dirents = root->get_dirents();
   //if there is nothing inside root, then clear root dirents
   if(dirents.size() == 2){
      dirents.clear();
   }else{
      //iterate through every root dirent
      for(auto d : dirents){
         wordvec data = {};
         //if the current dirent is not "." or "..", then call rmr
         //on that dirent, to delete its contents if it is a folder
         if(d.first.compare(".") != 0 && d.first.compare("..") != 0){
            if(d.second->get_file_type() == true){
               data.push_back("rmr");
               string new_dirname = "/" + d.first;
               data.push_back(new_dirname);
               fn_rmr(state, data);
            }
         }
      }
      //clear all files inside root
      dirents.clear();
   }
   //exit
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
   //If there is no directory path specified, print the conrents of cwd
   if(words.size() == 1) {
      //get cwd
      inode_ptr cwd;
      cwd = state.get_cwd();
      directory_entries& dirents = cwd->get_dirents();
      cout << ".:" << endl;
      //iterate through cwd dirents
      for (auto d: dirents) {
         //print file inode number
         inode_ptr d_ptr = d.second;
         cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
         //if directory type, then print a '/' after name 
         if(d_ptr->get_file_type() == true) {
            cout << setw(6) << to_string(d_ptr->get_contents()->size())
                << ' '; 
            cout << setw(2) << ' ' <<  d.first << "/" << endl;
         //if plain file, just print file name
         } else {
            cout << setw(6) << to_string(d_ptr->get_contents()->size())
                 << ' ';
            cout << setw(2) << ' ' << d.first << endl;
         }
      }
   } else { // print root
      string requested_path = words.at(1);
      //just root
      if(requested_path[0] == '/' && requested_path.size() == 1) {
         //get root 
         inode_ptr root;
         root = state.get_root();
         directory_entries& dirents = root->get_dirents();
         cout << "/:" << endl;
         //iterate through root dirents
         for (auto d: dirents) {
            inode_ptr d_ptr = d.second;
            //print inode number
            cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
            //if directory type, then print '/' after file name  
            if(d_ptr->get_file_type() == true) {
               cout << setw(6)
                    << to_string(d_ptr->get_contents()->size())
                    << ' ';
               cout << setw(2) << ' ' << d.first << "/" << endl;
            //if plain file, then just print file name
            } else {
               cout << setw(6)
                    << to_string(d_ptr->get_contents()->size())
                    << ' ';
               cout << setw(2) << ' ' << d.first << endl;
            }
         }
      } else{
         //if path name begins with '/', start from root, 
         inode_ptr curr_dir;
         if(requested_path[0] == '/') {
            curr_dir = state.get_root();
         //else start from cwd
         } else {
            curr_dir = state.get_cwd();
         }
         size_t i = 0;
         //split the path name into a wordvec divided by "/"
         wordvec data = split(requested_path, "/");
         //iterate through all the directories in the path
         while(i < data.size()) {
            // Throw error if does not exist
            if(!curr_dir->get_dirents().contains(data.at(i))) {
               throw command_error ("ls: " + requested_path + 
               ": No such file or directory");
            }else{ //go to next file
               inode_ptr ptr = curr_dir->get_dirents().find
                                  (data.at(i))->second;
               curr_dir = ptr;
            }
            //if file is plain file, then throw error
            if(curr_dir->get_file_type() == false &&
                     i != data.size() - 1){
               throw command_error("ls: "
               + requested_path + ": Not a directory");
            }
            i++;
         } 
         //if file is plain file, print info on file
         if(curr_dir->get_file_type() == false) {
            cout << "/:" << endl;
            cout << setw(6) << to_string(curr_dir->get_inode_nr())
                 << ' ';
            cout << setw(6)
                 << to_string(curr_dir->get_contents()->size())
                 << ' ';
            cout << setw(2) << ' ' << data.at(data.size()-1) << endl;
            return;
         }
         //get dirents of current folder
         directory_entries& dirents = curr_dir->get_dirents();
         cout << requested_path <<":" << endl;
         //iterate through each dirent and print file info
         for (auto d: dirents) {
            inode_ptr d_ptr = d.second;
            cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
            if(d_ptr->get_file_type() == true) {
               cout << setw(6)
                    << to_string(d_ptr->get_contents()->size())
                    << ' ';
               cout << setw(2) << ' ' << d.first << "/" << endl;
            } else {
               cout << setw(6)
                    << to_string(d_ptr->get_contents()->size())
                    << ' ';
               cout << setw(2) << ' ' << d.first << endl;
            }
         }
      }   
   }
}

//recursive lsr helper function
static void rec_lsr(inode_state& state, inode_ptr& curr_dir) {
   int num_directories = 0;
   //get current dirents
   directory_entries& dirents = curr_dir->get_dirents();
   inode_ptr path_dir = curr_dir;
   //print current pwd
   string total_path = "";
   while(path_dir != state.get_root()) {
      total_path = path_dir->get_inode_path() + total_path;
      inode_ptr ptr = path_dir->get_dirents().find("..")->second;
      path_dir = ptr;
   }
   if(curr_dir == state.get_root()) total_path += "/";
   cout<< total_path << ":" << endl;
   //iterate through current dirents
   for(auto d: dirents) {
      inode_ptr d_ptr = d.second;
      //print current file info based on whehter it is plai file
      //or a directory
      cout << setw(6) << to_string(d_ptr->get_inode_nr()) << ' ';
      if(d_ptr->get_file_type() == true) {
         num_directories++;
         cout << setw(6)
              << to_string(d_ptr->get_contents()->size())
              << ' ';
         cout << setw(2) << ' ' << d.first << "/" << endl;
      } else {
         cout << setw(6)
              << to_string(d_ptr->get_contents()->size())
              << ' ';
         cout << setw(2) << ' ' << d.first << endl;
      }
   }
   
   //if there is nothing in the current directory, return (base case)
   if(num_directories == 2) return;
   
   //iterate through each dirent, and if folder, then recurse on that
   //folder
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
   //iterate through all pathnames specified, and ls
   //on each path
   for(size_t index = 1; index < words.size(); index++) {
      //get current pathname, if starts with '/', begin
      //from root, else begin from cwd
      string pathname = words.at(index);
      inode_ptr curr_dir;
      if(pathname[0] == '/') {
         curr_dir = state.get_root();
      } else {
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      //split pathname into wordvec divided by '/'
      wordvec data = split(pathname, "/");
      //iterate through path
      while (i < data.size()) {
         //if file does not exit, throw error
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error("lsr: " + pathname +
            ": No such file or directory");
         }
         //go to next file
         inode_ptr ptr = curr_dir->get_dirents().
                        find(data.at(i))->second;
         curr_dir = ptr;
         //if file is a plain file, then throw error
         if(curr_dir->get_file_type() == false && i !=
            data.size() - 1) {
            throw command_error("lsr: " + pathname +
                  ": No such file or directory");
         }
         i++;
      }
      //recurse ls on file
      rec_lsr(state, curr_dir);
   }
}


void fn_make (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   string pathname = words.at(1); // Get the file name
   inode_ptr curr_dir; // Pointer to cwd
   //if path begins with '/', start from root, else cwd
   if(pathname[0] == '/') {
      curr_dir = state.get_root();
   } else {
      curr_dir = state.get_cwd();
   }
   
   size_t i = 0;
   //split pathname into wordvec
   wordvec data = split(pathname, "/");
   //iterate through path
   while (i < data.size()-1) {
      //if file does not exit, throw error
      if(!curr_dir->get_dirents().contains(data.at(i))) {
         throw command_error("make: " + pathname + 
             ": No such file or directory");
      }
      //go to next file 
      inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      i++;
   }
   //Check to see if file already exists
   if(curr_dir->get_dirents().contains(data.at(data.size()-1))) {
      // File exists
      inode_ptr existing_file_ptr;
      existing_file_ptr =
      curr_dir->get_dirents().find(data.at(data.size()-1))->second;

      if(existing_file_ptr->get_file_type() == true) { // is a directory
         throw command_error ("make: Nothing to be done for '" 
                             + pathname + "'.");        
      } else {
         // Replace contents
         existing_file_ptr->get_contents()->writefile(words);
      }
   } else {
      // Making file and writing to it
      inode_ptr new_file =
      curr_dir->get_contents()->mkfile(data.at(data.size()-1));
      directory_entries& dirents = curr_dir->get_dirents();
      dirents.insert(dirent_type(data.at(data.size()-1), new_file));
      new_file->get_contents()->writefile(words);
   }
}

void fn_mkdir (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   //get pathname
   string pathname = words.at(1);
   inode_ptr curr_dir;
   //if pathnae begins with a '/', start from root, else cwd
   if(pathname[0] == '/') {
      curr_dir = state.get_root();
   } else {
      curr_dir = state.get_cwd();
   }  

   size_t i = 0;
   //split pathname into wordvec
   wordvec data = split(pathname, "/");
   //iterate through path
   while(i < data.size()-1) {
      //if file does not exit, throw error 
      if(!curr_dir->get_dirents().contains(data.at(i))) {
         throw command_error("mkdir: " + data.at(i) + 
                   ": No such file or directory");
      }
      //go to next file
      inode_ptr ptr = curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      //if plain file, throw error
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
   else { //make new directory and add it dirents "." and ".." amd
          //add it to the dirents of the parent directory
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
   //loop through words and add it to new prompt
   for(string i: words) {
      if(index >= 1) {
         result += i;
         result += " ";
      }
      index++;
   }
   //set new prompt
   state.prompt(result);
}

void fn_pwd (inode_state& state, const wordvec& words) {
   //get cwd
   inode_ptr curr_dir = state.get_cwd();
   //if cwd == root, print "/"
   if(curr_dir == state.get_root()){
      cout << "/";
   }
   //if user tried to pass args, throw error
   if(words.size() > 1){
      throw command_error("pwd: too many arguments");
   }
   //keep track of pwd
   string total_path = "";
   //backtrack from cwd to root  
   while(curr_dir != state.get_root()){
      //add file name to pwd and go to next file
      total_path = curr_dir->get_inode_path() + total_path;
      inode_ptr ptr = curr_dir->get_dirents().find("..")->second;
      curr_dir = ptr;
   }
   //print pwd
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
   //if path begins with "/", start from root, else start from cwd
   if(path[0] == '/'){
      curr_dir = state.get_root();
   }else{
      curr_dir = state.get_cwd();
   }
   size_t i = 0;
   //split path into wordvec
   wordvec data = split(path, "/");
   //iterate through path
   while(i < data.size()){
      //if file does not exist, throw error
      if(!curr_dir->get_dirents().contains(data.at(i))){
         throw command_error("rm: " + path
                     + ": No such file or directory");
      }
      //set parent to cwd
      parent = curr_dir;
      //go to next file
      inode_ptr ptr =
      curr_dir->get_dirents().find(data.at(i))->second;
      curr_dir = ptr;
      i++;
   }
   //if file is plain type, then remove file from parent dir 
   if(curr_dir->get_file_type() == false){
      string filename = data.at(data.size() - 1);
      parent->get_dirents().erase(filename);
   //if directory and is empty, erase contents and remove from
   //parent   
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

//recursive helper function to remove files
static void rec_rem(inode_state& state, inode_ptr curr_dir,
                               inode_ptr parent, string name){
   //get current dirents
   directory_entries& dirents = curr_dir->get_dirents();
   //iterate through dirents
   for(auto d: dirents) {
      inode_ptr d_ptr = d.second;
      string dirname = d.first;
      //if directory and not "." or "..", then recurse remove contents
      if(dirname.compare(".") != 0 && dirname.compare("..") != 0) {
         if(d_ptr->get_file_type() == true){
            rec_rem(state, d_ptr, curr_dir, dirname);
         }           
      }
   }
   //remove file from parent
   curr_dir->get_contents()->remove(name);
   parent->get_dirents().erase(name);
   return;
}

void fn_rmr (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   //remove all directories specified
   for(size_t index = 1; index < words.size(); index++) {
      //get pathname
      string pathname = words.at(index);
      inode_ptr parent = nullptr;
      inode_ptr curr_dir;
      //if pathname starts with '/', start from root, else cwd
      if(pathname[0] == '/') {
         curr_dir = state.get_root();
      } else {
         curr_dir = state.get_cwd();
      }
      size_t i = 0;
      //split pathname into wordvec
      wordvec data = split(pathname, "/");
      //iterate through path
      while (i < data.size()) {
         //if file does not exist, then throw error
         if(!curr_dir->get_dirents().contains(data.at(i))) {
            throw command_error("rmr: " + pathname +
            ": No such file or directory");
         }
         //go to next file
         parent = curr_dir;
         inode_ptr ptr = curr_dir->get_dirents().
                        find(data.at(i))->second;
         curr_dir = ptr;
         i++;
      }
      //recursively remove file contents
      rec_rem(state, curr_dir, parent, data.at(data.size() - 1));
   }
}


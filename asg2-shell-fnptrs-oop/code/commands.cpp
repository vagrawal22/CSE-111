// $Id: commands.cpp,v 1.26 2022-01-26 16:10:27-08 - - $

#include "commands.h"
#include "debug.h"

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
   string filename = words.at(1);
   cout << "in cat" << endl;
   inode_ptr cwd;
   cwd = state.get_cwd();
   //cout << "cwd = " << state.get_cwd() << endl; 
   if(!cwd->get_dirents().contains(filename)){
      throw command_error ("cat: " + filename + 
                ": No such file or directory");
      return;
   }else{
      inode_ptr file_node;
      file_node = cwd->get_dirents().find(filename)->second;
      /*if(file_node->get_contents()->file_type() == DIRECTORY_TYPE){
         throw command_error ("cat: " + filename + 
                ": No such file or directory"); // CHECK!
      } else {
         // Print out file
      }*/
   }
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_cd (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_echo (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   cout << word_range (words.cbegin() + 1, words.cend()) << endl;
}

void fn_exit (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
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
}

void fn_lsr (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}


void fn_make (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
   string filename = words.at(1); // Get the file name
   inode_ptr cwd; // Pointer to cwd
   //inode_ptr file_node;
   cwd = state.get_cwd();
   //Check to see if file already exists
   if(cwd->get_dirents().contains(filename)) {
      // File exists
      inode_ptr existing_file_ptr;
      existing_file_ptr = cwd->get_dirents().find(filename)->second;
      //cout << "existing id number: " << to_string(existing_file_ptr->get_inode_nr()) << endl;
      //cout << "file type: " << to_string(existing_file_ptr->get_file_type()) << endl;
      if(existing_file_ptr->get_file_type() == true) { // is a directory
         throw command_error ("make: Nothing to be done for '" 
                             + filename + "'.");        
      } else {
         // Replace contents
         existing_file_ptr->get_contents()->writefile(words);
      }
   } else {
      // Making file and writing to it
      //cout << "we are making a new file" << endl;
      inode_ptr new_file = cwd->get_contents()->mkfile(filename);
      directory_entries& dirents = cwd->get_dirents();
      dirents.insert(dirent_type(filename, new_file));
      new_file->get_contents()->writefile(words);
      //cout << "file type: " << to_string(new_file->get_file_type()) << endl;
   }
}

void fn_mkdir (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);  
}

void fn_prompt (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_pwd (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_rm (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}

void fn_rmr (inode_state& state, const wordvec& words) {
   DEBUGF ('c', state);
   DEBUGF ('c', words);
}


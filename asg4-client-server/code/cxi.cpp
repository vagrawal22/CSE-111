// -- Vani Agrawal vagrawa3@ucsc.edu
// -- Pamela Cheema pacheema@ucsc.edu
// $Id: cxi.cpp,v 1.6 2021-11-08 00:01:44-08 - - $

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <fstream>
using namespace std;

#include <libgen.h>
#include <sys/types.h>
#include <unistd.h>

#include "debug.h"
#include "logstream.h"
#include "protocol.h"
#include "socket.h"


logstream outlog (cout);
struct cxi_exit: public exception {};

unordered_map<string,cxi_command> command_map {
   {"exit", cxi_command::EXIT},
   {"help", cxi_command::HELP},
   {"ls"  , cxi_command::LS  },
   {"get" , cxi_command::GET },
   {"rm"  , cxi_command::RM  },
   {"put" , cxi_command::PUT },
};

static const char help[] = R"||(
exit         - Exit the program.  Equivalent to EOF.
get filename - Copy remote file to local host.
help         - Print help summary.
ls           - List names of files on remote server.
put filename - Copy local file to remote host.
rm filename  - Remove file from remote server.
)||";

void cxi_help() {
   cout << help;
}

void cxi_ls (client_socket& server) {
   cxi_header header;
   header.command = cxi_command::LS;
   DEBUGF ('h', "sending header " << header << endl);
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   DEBUGF ('h', "received header " << header << endl);
   if (header.command != cxi_command::LSOUT) {
      cout << "sent LS, server did not return LSOUT" << endl;
      cout << "server returned " << header << endl;
   }else {
      size_t host_nbytes = ntohl (header.nbytes);
      auto buffer = make_unique<char[]> (host_nbytes + 1);
      recv_packet (server, buffer.get(), host_nbytes);
      DEBUGF ('h', "received " << host_nbytes << " bytes");
      buffer[host_nbytes] = '\0';
      cout << buffer.get();
   }
}

void cxi_rm (client_socket& server, char *file_name) {
   //set the header file name
   cxi_header header;
   //set the cxi command
   header.command = cxi_command::RM;
   strncpy(header.filename, file_name, sizeof(header.filename));
   //send and receive packet with header
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   //if not successful, throw error
   if (header.command != cxi_command::ACK) {
      cout << "cxi: " << file_name << 
             ": No such file or directory" << endl;
   } else {
      cout << "OK" << endl;
   }
}

void cxi_get (client_socket& server, char *file_name) {
   //set the header file name
   cxi_header header;
   //set cxi command
   header.command = cxi_command::GET;
   strncpy(header.filename, file_name, sizeof(header.filename));
   //send and receive packet with header
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   //if not successful, throw error
   if (header.command != cxi_command::FILEOUT) {
      cout << "cxi: " << header.filename << 
                   ": No such file or directory." << endl;
   }else {
      //get file size
      size_t host_nbytes = ntohl (header.nbytes);
      //create buffer
      auto buffer = make_unique<char[]> (host_nbytes + 1);
      //receive packet with buffer
      recv_packet (server, buffer.get(), host_nbytes);
      //print file info
      cout << "cxi: filename: " << file_name << ", nbytes: " <<
                       host_nbytes << endl;
      //null terminate
      buffer[host_nbytes] = '\0';
      //create or open file
      ofstream file(file_name, ios::binary);
      //write to file from buffer
      file.write(buffer.get(), host_nbytes);
      //close file
      file.close();
   }
}

void cxi_put (client_socket& server, char *file_name) {
   //set header file name
   cxi_header header;
   //set cxi command
   header.command = cxi_command::PUT;
   strncpy(header.filename, file_name, sizeof(header.filename));
   //open file
   ifstream file(file_name, ios::binary);
   //if not able to open file, throw error
   if(!file) {
      cout << "cxi: " << header.filename <<
             ": No such file or directory" << endl;
      return;
   }
   //get file length
   file.seekg(0, file.end);
   size_t size = file.tellg();
   file.seekg(0, file.beg);
   //set file size in header
   header.nbytes = htonl(size);
   //create buffer
   auto buffer = make_unique<char[]> (size + 1);
   //read file into buffer
   file.read(buffer.get(), size);
   //null terminate
   buffer[size] = '\0';
   //close file
   file.close();
   //send packet with header
   send_packet (server, &header, sizeof header);
   //send packet with buffer
   send_packet (server, buffer.get(), size);
   recv_packet (server, &header, sizeof header);
   //if not successful, throw error
   if (header.command != cxi_command::ACK) {
      cout << "cxi: " << header.filename << 
             ": No such file or directory" << endl; 
   }else {
      cout << "OK" << endl;
   }
}


void usage() {
   cerr << "Usage: " << outlog.execname() << " host port" << endl;
   throw cxi_exit();
}

pair<string,in_port_t> scan_options (int argc, char** argv) {
   for (;;) {
      int opt = getopt (argc, argv, "@:");
      if (opt == EOF) break;
      switch (opt) {
         case '@': debugflags::setflags (optarg);
                   break;
      }
   }
   if (argc - optind != 2) usage();
   string host = argv[optind];
   in_port_t port = get_cxi_server_port (argv[optind + 1]);
   return {host, port};
}

int main (int argc, char** argv) {
   outlog.execname (basename (argv[0]));
   outlog << to_string (hostinfo()) << endl;
   try {
      auto host_port = scan_options (argc, argv);
      string host = host_port.first;
      in_port_t port = host_port.second;
      outlog << "connecting to " << host << " port " << port << endl;
      client_socket server (host, port);
      outlog << "connected to " << to_string (server) << endl;
      for (;;) {
         string line;
         getline (cin, line);
         if (cin.eof()) throw cxi_exit();
         //bool to check if the file is a directory
         bool is_dir = false;
         char *line_cpy = strdup(line.c_str());
         //char *line_cpy = new char[line.size() + 1];
         //strncpy(line_cpy, line.data(), line.size());
         //strncpy(line_cpy, line.c_str(), sizeof line.c_str());
         //tolkenize to get the command name
         char *cmd_name = strtok_r(line_cpy, " ", &line_cpy);
         //tokenize to get the file name
         char *file_name = strtok_r(line_cpy, " ", &line_cpy);
         //check if there was more than one file passed
         char *error_file = strtok_r(line_cpy, " ", &line_cpy);
         //char * file_name = NULL;
         //char * error_file = NULL;
         const auto& itor = command_map.find (cmd_name);
         cxi_command cmd = itor == command_map.end()
                         ? cxi_command::ERROR : itor->second;
         //if the file name is not null, then check if it is a 
         //directory
         if(file_name != NULL) {
            for(size_t i = 0; i < sizeof(file_name); i++) {
               if(file_name[i] == '/') is_dir = true;
            }
         }
         //delete[] line_cpy;
         switch (cmd) {
            case cxi_command::EXIT:
               //free(line_cpy);
               throw cxi_exit();
               break;
            case cxi_command::HELP:
               cxi_help();
               break;
            case cxi_command::LS:
               cxi_ls (server);
               break;
            case cxi_command::GET:
               //if the file name is valid, throw error if
               //directory, else call cxi_get on file
               if(file_name != NULL && error_file == NULL){
                  if(is_dir) {
                     cout << "cxi: " << file_name << 
                       ": Is a directory" << endl;
                  } else {
                     cxi_get (server, file_name);
                  }
               //if no file passed in
               }else{
                  cout << "No file specified" << endl;
               }
               break;
            case cxi_command::RM:
               //if the file name is valid, throw error if
               //directory, else call cxi_rm on file
               if(file_name != NULL && error_file == NULL) {
                  if(is_dir) {
                     cout << "cxi: " << file_name << 
                       ": Is a directory" << endl;
                  } else {
                     cxi_rm (server, file_name);
                  }
               //if no file passed in
               } else {
                  cout << "No file specified" << endl;
               }
               break;
            case cxi_command::PUT:
               //if the file name is valid, throw error if
               //directory, else call cxi_put on file
               if(file_name != NULL && error_file == NULL) {
                  if(is_dir) {
                     cout << "cxi: " << file_name << 
                       ": Is a directory" << endl;
                  } else {
                     cxi_put (server, file_name);
                  }
               //if no file passed in
               } else {
                  cout << "No file specified" << endl;
               }
               break;
            default:
               outlog << line << ": invalid command" << endl;
               break;
         }
         //delete[] line_cpy;
         //delete[] error_file;
         //free(line_cpy);
         //line_cpy = NULL;
         //delete(server);
      }
   //delete(server);
   }catch (socket_error& error) {
      outlog << error.what() << endl;
   }catch (cxi_exit& error) {
      DEBUGF ('x', "caught cxi_exit");
   }
   return 0;
}


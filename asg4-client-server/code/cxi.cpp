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
   cxi_header header;
   header.command = cxi_command::RM;
   strncpy(header.filename, file_name, sizeof(header.filename));
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   if (header.command != cxi_command::ACK) {
      cout << "sent RM, server did not return ACK" << endl;
      cout << "server returned " << header << endl;
   } else {
      cout << "OK" << endl;
   }
}

void cxi_get (client_socket& server, char *file_name) {
   cxi_header header;
   header.command = cxi_command::GET;
   strncpy(header.filename, file_name, sizeof(header.filename));
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   if (header.command != cxi_command::FILEOUT) {
      cout << "sent GET, server did not return FILEOUT" << endl;
      cout << "server returned " << header << endl;
   }else {
      cout << "OK" << endl;     
      size_t host_nbytes = ntohl (header.nbytes);
      auto buffer = make_unique<char[]> (host_nbytes + 1);
      recv_packet (server, buffer.get(), host_nbytes);
      buffer[host_nbytes] = '\0';
      ofstream file(file_name, ios::binary);
      file.write(buffer.get(), host_nbytes);
      file.close();
   }
}

void cxi_put (client_socket& server, char *file_name) {
   cxi_header header;
   header.command = cxi_command::GET;
   strncpy(header.filename, file_name, sizeof(header.filename));
   send_packet (server, &header, sizeof header);
   recv_packet (server, &header, sizeof header);
   if (header.command != cxi_command::FILEOUT) {
      cout << "sent GET, server did not return FILEOUT" << endl;
      cout << "server returned " << header << endl;
   }else {
      cout << "OK" << endl;
      size_t host_nbytes = ntohl (header.nbytes);
      auto buffer = make_unique<char[]> (host_nbytes + 1);
      recv_packet (server, buffer.get(), host_nbytes);
      buffer[host_nbytes] = '\0';
      ofstream file(file_name, ios::binary);
      file.write(buffer.get(), host_nbytes);
      file.close();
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
         char *line_cpy = strdup(line.c_str());
         char *cmd_name = strtok_r(line_cpy, " ", &line_cpy);
         char *file_name = strtok_r(line_cpy, " ", &line_cpy);
         const auto& itor = command_map.find (cmd_name);
         cxi_command cmd = itor == command_map.end()
                         ? cxi_command::ERROR : itor->second;

         switch (cmd) {
            case cxi_command::EXIT:
               throw cxi_exit();
               break;
            case cxi_command::HELP:
               cxi_help();
               break;
            case cxi_command::LS:
               cxi_ls (server);
               break;
            case cxi_command::GET:
               if(file_name != NULL){
                  cxi_get (server, file_name);
                  cout << "file: " <<  file_name << endl;
               }else{
                  cout << "No file specified" << endl;
               }
               break;
            case cxi_command::RM:
               if(file_name != NULL) {
                  cout << "file: " << file_name << endl;
                  cxi_rm (server, file_name);
               } else {
                  cout << "No file specified" << endl;
               }
               break;
            case cxi_command::PUT:
               if(file_name != NULL) {
                  cout << "file: " << file_name << endl;
                  cxi_put (server, file_name);
               } else {
                  cout << "No file specified" << endl;
               }
               break;
            default:
               outlog << line << ": invalid command" << endl;
               break;
         }
      }
   }catch (socket_error& error) {
      outlog << error.what() << endl;
   }catch (cxi_exit& error) {
      DEBUGF ('x', "caught cxi_exit");
   }
   return 0;
}


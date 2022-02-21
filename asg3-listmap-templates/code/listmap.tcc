// -- Vani Agrawal vagrawa3@ucsc.edu
// -- Pamela Cheema pacheema@ucsc.edu
// $Id: listmap.tcc,v 1.15 2019-10-30 12:44:53-07 - - $

#include "listmap.h"
#include "debug.h"

//
/////////////////////////////////////////////////////////////////
// Operations on listmap.
/////////////////////////////////////////////////////////////////
//

//
// listmap::~listmap()
//
template <typename key_t, typename mapped_t, class less_t>
listmap<key_t,mapped_t,less_t>::~listmap() {
   DEBUGF ('l', reinterpret_cast<const void*> (this));
   while(!empty()) { // empty map
      erase(begin()); // delete head
   }
}

//
// iterator listmap::insert (const value_type&)
//
template <typename key_t, typename mapped_t, class less_t>
typename listmap<key_t,mapped_t,less_t>::iterator
listmap<key_t,mapped_t,less_t>::insert (const value_type& pair) {
   DEBUGF ('l', &pair << "->" << pair);
   
   //bool to indicate if key was found in map
   bool foundKey = false;
   
   //node pointer to first element in map
   node* curr = anchor()->next;
   //iterate through map
   for(iterator itor = begin(); itor != end(); ++itor){
      //if key of pair already exists in map, then replace its value
      if(!less(pair.first, itor->first) && !less(itor->first, pair.first)) {
         //set the value of the key found in map to the 
         //new value from pair
         itor->second = pair.second;
         //map key value sucessfully updated
         foundKey = true;
         break;
      //else if the current key is not less than that pair key, then
      //insert the pair in front of the node
      }else if(!less(itor->first, pair.first)){
         //get previous node of curr node
         node *prev = curr->prev;
         //get next node of curr node
         node *next = curr;
         //make a new node with links of next as curr->next and
         //prev as curr->prev and value as the pair param
         node *new_node = new node(next, prev, pair);
         //set curr->prev->next to the new node
         prev->next = new_node;
         //set the curr->next->prev to the new node
         next->prev = new_node;
         //new node successfully insert
         foundKey = true;
         break; // break if successfully inserted
      }
      //move curr pointer
      curr = curr->next;
   }

   //if the key was not found, then insert in front of the
   //end of the list 
   if(foundKey == false){
      node *prev = anchor()->prev;
      node *next = anchor();
      node* new_node = new node(next, prev, pair);
      prev->next = new_node;
      next->prev = new_node;
   }

   return iterator();
}

//
// listmap::find(const key_type&)
//
template <typename key_t, typename mapped_t, class less_t>
typename listmap<key_t,mapped_t,less_t>::iterator
listmap<key_t,mapped_t,less_t>::find (const key_type& that) {
   DEBUGF ('l', that);
   
   //iterate through map
   //if key is found in map, then return iterator
   for(iterator itor = begin(); itor != end(); ++itor){
      if(!less(itor->first, that) && !less(that, itor->first)){
         return itor;
      }
   }
   
   //key was not found, return end
   return end();
}

//
// iterator listmap::erase (iterator position)
//
template <typename key_t, typename mapped_t, class less_t>
typename listmap<key_t,mapped_t,less_t>::iterator
listmap<key_t,mapped_t,less_t>::erase (iterator position) {
   DEBUGF ('l', &*position);
   
   //if position exists in the map, then delete it
   if(find(position->first) == position){
      //set curr node to the beginning of map
      node* curr = anchor()->next;
      //iterate through map
      for(iterator itor = begin(); itor != end(); ++itor){
         //if the position is found, delete it and return 
         //the next iterator in the map
         if(!less(itor->first, position->first) && !less(position->first, itor->first)){
            node *prev = curr->prev;
            node *next = curr->next;
            prev->next = next;
            next->prev = prev;
            ++itor; // increment itor
            delete(curr); // free memory
            return itor;
         }
         //move curr to curr->next
         curr = curr->next;
      }
   }  
   
   //if position was not found, return end
   return end(); //check with TA what should be returned
}



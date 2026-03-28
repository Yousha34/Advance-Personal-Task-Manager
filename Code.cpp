#include <iostream>
#include <vector>
#include <string>
using namespace std ;

class trie_node ;

class node{

    public:

        char key ;
        node* next ;
        trie_node* child ;

        node( char alphabet ){

            key = alphabet ;
            next = NULL ;
            child = NULL ;

        }
} ;

class hashing{

    public:

        int buckets ;
        node** arr ;

        hashing(){

            buckets = 27 ;
            arr = new node*[buckets] ;

            for( int i = 0; i < buckets; i++ ){
                arr[i] = NULL ;
            }
        }

        ~hashing(){

            for( int i = 0; i < buckets; i++ ){
                delete arr[i] ;
            }

            delete[] arr ;
        }

        int hash_function( char alphabet ){

            if( alphabet == ' ' ){
                return 26 ; // Space gets its own bucket
            }

            return alphabet - 'a' ;
        }

        void insert( char alphabet, trie_node* child ){

            int index = hash_function( alphabet ) ;

            if( arr[index] == NULL ){
                arr[index] = new node( alphabet ) ;
            }

            arr[index] -> child = child ;
        }

        trie_node* get_child( char alphabet ){

            int index = hash_function( alphabet ) ;

            if( arr[index] != NULL ){
                return arr[index] -> child ;
            }

            return NULL ;
        }

        bool search( char alphabet ){

            if( arr[ hash_function( alphabet ) ] != NULL ){
                return true ;
            }

            return false ;
        }
} ;

class stack{

    public:

        vector< pair<trie_node*, string> > arr ;

        void push( pair<trie_node*, string> value ){
            arr.push_back( value ) ;
        }

        void pop(){

            if( arr.empty() ){

                cout << "\nUnderflow" << endl ;
                return ;

            }

            arr.pop_back() ;
        }

        pair<trie_node*, string> show_top(){

            if( arr.empty() ){
                cout << "\nUnderflow" << endl ;
            }

            return arr.back() ;
        }

        bool empty_or_not(){
            return arr.empty() ;
        }
}  ;

class trie_node{

    public:

        hashing children ;
        bool word_end ;

        trie_node(){
            word_end = false ;
        }
} ;

class trie{

    public:

        trie_node* root ;

        trie(){
            root = new trie_node() ;
        }

        bool insert( string word ){

            for( int i = 0; i < word.length(); i++ ){

                if( ( word[i] < 'a' || word[i] > 'z' ) && word[i] != ' ' ){

                    cout << "\nPlz only input lowercase characters" << endl ;
                    return false ;

                }
            }

            trie_node* temp = root ;

            for( int i = 0; i < word.length(); i++ ){

                char alphabet = word[i] ;

                if( temp -> children.search( alphabet ) == false ){

                    trie_node* new_node = new trie_node() ;
                    temp -> children.insert( alphabet, new_node ) ;

                }

                temp = temp -> children.get_child( alphabet ) ;
            }

            temp -> word_end = true ;
            return true ;
        }
       
        vector<string> search_prefix( string prefix ){

            trie_node* temp = root ;

            for( int i = 0; i < prefix.length(); i++ ){

                char alphabet = prefix[i] ;

                if( temp -> children.search( alphabet ) == false ){
                    return {} ;
                }

                temp = temp -> children.get_child( alphabet ) ;

                if( temp == NULL ) {
                    return {} ;
                }
            }

            vector<string> result ;

            stack stack_obj ;
            stack_obj.push( { temp, prefix } ) ;

            while( stack_obj.empty_or_not() == false ){

                pair<trie_node*, string> top  ;
                trie_node* current_node  ;
                string current_prefix  ;

                top = stack_obj.show_top() ;

                current_node = top.first ;
                current_prefix = top.second ;

                stack_obj.pop() ;

                if( current_node -> word_end ){
                    result.push_back( current_prefix ) ;
                }

                for( char alphabet = 'a'; alphabet <= 'z'; alphabet++ ){

                    trie_node* child = current_node -> children.get_child( alphabet ) ;

                    if( child != NULL ){
                        stack_obj.push( {child, current_prefix + alphabet} ) ;
                    }
                }

                trie_node* space_child = current_node -> children.get_child( ' ' );

                if( space_child != NULL ){
                    stack_obj.push( {space_child, current_prefix + ' '} ) ;
                }

            }

            return result ;
        }
        
        bool delete_word( string word ){
            return delete_helper( root, word, 0 ) ;
        }

        bool delete_helper( trie_node* current, string word, int index ){

            if( index == word.size() ){

                if( !current -> word_end ){
                    return false ;
                }

                current -> word_end = false ;

                for( char alphabet = 'a'; alphabet <= 'z'; alphabet++ ){

                    if( current -> children.get_child( alphabet ) != NULL ){
                        return false ;
                    }
                }

                if( current -> children.get_child( ' ' ) != NULL )  {
                    return false ;
                }

                return true ;
            }

            char alphabet = word[index] ;
            trie_node* child = current -> children.get_child( alphabet ) ;

            if( child == NULL ){
                return false ;
            }

            bool delete_child = delete_helper( child, word, index + 1 ) ;

            if( delete_child ){
                
                delete child ;
                child = nullptr ;
                
                current -> children.insert( alphabet, NULL ) ;

                if( !current->word_end ){

                    bool has_children = false ;

                    for( char alphabet = 'a'; alphabet <= 'z'; alphabet++ ){

                        if( current->children.get_child(alphabet) != NULL ){

                            has_children = true;
                            break;

                        }
                    }

                    if( has_children == false ){
                        return true ;
                    }
                }
            }

            return false ;
        }
} ;

class max_heap{

    public :

        vector< pair<string, int> > brr ;

        void swap( int index_01, int index_02 ){

            pair<string, int> temp = brr[index_01];
            brr[index_01] = brr[index_02];
            brr[index_02] = temp;

        }

        void insertion( const string &key, int value ){

            brr.push_back( {key, value} ) ;
            int index = brr.size() - 1 ;

            while( index > 0 && brr[ (index - 1)/2 ].second < brr[index].second ){

                swap( ( index-1 )/2, index ) ;
                index = ( index-1 )/2 ;

            }
        }

        void heapify( int index ){

            int largest = index ;
            int left = ( 2 * index ) + 1 ;
            int right = ( 2 * index ) + 2 ;

            if( left < brr.size() && brr[left].second > brr[largest].second ){
                largest = left ;
            }

            if( right < brr.size() && brr[right].second > brr[largest].second ){
                largest = right ;
            }

            if( largest != index ){

                swap( index, largest ) ;
                heapify( largest ) ;

            }
        }

        void delete_specific( const string &word ){

            int index = -1 ;

            for ( int i = 0; i < brr.size(); i++ ){

                if( brr[i].first == word ){

                    index = i ;
                    break ;

                }
            }

            if( index == -1 ){
                return ;
            }

            brr[index] = brr.back() ;
            brr.pop_back() ;

            if( index > 0 && brr[index].second > brr[ ( index - 1 )/2 ].second ){

                while ( index > 0 && brr[( index - 1 ) / 2].second < brr[index].second ){

                    swap( ( index-1 )/2, index ) ;
                    index = ( index-1 ) / 2 ;

                }
            }
            else{
                heapify( index ) ;
            }
        }

        void heap_sort(){

            vector< pair<string, int> > sorted_brr ;

            while ( !brr.empty() ){

                sorted_brr.push_back( brr[0] ) ;

                brr[0] = brr.back() ;
                brr.pop_back() ;

                if( !brr.empty() ){
                    heapify( 0 ) ;
                }
            }

            for( int i = 0; i < sorted_brr.size(); i++ ){

                cout << i+1 << ") " 
                     << sorted_brr[i].first << " : " 
                     << sorted_brr[i].second << endl ;

            }

            cout << endl ;
            brr = sorted_brr ;

        }

        void display(){

            heap_sort() ;
            return ;

        }
};

int main(){

    trie obj ;
    max_heap heap ;

    while( true ){

        int choice ;

        cout << "============================================================" << endl
             << "             Welcome to Personal Task Manager " << endl
             << "============================================================" << endl
             << "                  Manage Task with Ease      " << endl << endl
             << "              ||||||||| Main Menu ||||||||| " << endl
             << "              |||                       ||| " << endl
             << "              |||    1. Insert Task     ||| " << endl
             << "              |||    2. Search Task     ||| " << endl
             << "              |||    3. Delete Task     ||| " << endl
             << "              |||    4. Show All Task   ||| " << endl
             << "              |||    0. Exit            ||| " << endl
             << "              |||                       ||| " << endl
             << "              ||||||||||||||||||||||||||||| " << endl << endl
             << "Enter Your Choice: " ;

        cin >> choice ;
        cout << "\n============================================================" << endl << endl ;

        switch( choice ){

            case 0 : {

                cout << "  Thank You For Using Personal Task Manager. Exiting ....." << endl 
                     << "============================================================" << endl ;
      
                break ;
            }

            case 1 : {

                string word ;
                int priority ;

                cin.ignore() ;
                cout << "Enter Task Name: " ;
                getline( cin, word ) ;

                cout << "Enter Priority: " ;
                cin >> priority ;

                if( obj.insert( word ) ){

                    heap.insertion( word, priority ) ;
                    cout << "\nTask Inserted Successfully!" << endl << endl ;

                }

                break ;
            }

            case 2 : {

                string word ;
                
                cout << "Enter task's prefix to search : " ;
                cin >> word ;

                vector<string> words = obj.search_prefix( word ) ;

                if( words.empty() ){
                    cout << "No task found" << endl << endl ;
                }
                else{

                    cout << "\nTasks with prefix \"" << word << "\" :" << endl ;

                    for( int i = 0; i < words.size(); i++ ){
                        cout << "-> " << words[i] << endl ;
                    }

                    cout << endl ;
                }

                break ;
            }

            case 3 : {

                string word ;

                cin.ignore() ;
                cout << "Enter the task to Delete: " ;
                getline( cin, word ) ;

                obj.delete_word( word )  ;
                heap.delete_specific( word ) ;

                break ;
            }

            case 4 :{
                
                heap.display() ;
                break ;

            }

            default : {

                cout << endl
                     << "               # # # # #    # # # # #    # # # # #    # # # # #    # # # # #         " << endl
                     << "               ##           ##      ##   ##      ##   ##     ##    ##      ##        " << endl
                     << "               ##           ##      ##   ##      ##   ##     ##    ##      ##        " << endl
                     << "               ##           ##      ##   ##      ##   ##     ##    ##      ##        " << endl
                     << "               # # # # #    # # # # #    # # # # #    ##     ##    # # # # #         " << endl
                     << "               ##           ##  ##       ##  ##       ##     ##    ##  ##            " << endl
                     << "               ##           ##   ##      ##   ##      ##     ##    ##   ##           " << endl
                     << "               ##           ##    ##     ##    ##     ##     ##    ##    ##          " << endl
                     << "               # # # # #    ##     ##    ##     ##    # # # # #    ##     ##         " << endl
                     << "                                       Invalid Input!                                " << endl << endl ;
                
                break ;
            }
        }

        if( choice == 0 ){
            break ;
        }
    }

    return 0 ;
}
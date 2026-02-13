/***************************************************************************** 
 *
 * HPCvector class header
 *
 * Craig C. Douglas
 * History:
 *      Tue Feb  3 10:02:12 MST 2026    ccd     home
 *      Tue Feb 10 15:26:43 MST 2026    ccd     home
 *
 *****************************************************************************/

#ifndef H_HPCvector
#define H_HPCvector

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <math.h>

using namespace std;


// HPCvector definition

class HPCvector {
    public:
        // Defined on 2/4/2025
        HPCvector();                                // Basic constructor
        HPCvector( int N );                         // Constructor with number of rows/columns
        HPCvector( const HPCvector& vc );           // Copy
        ~HPCvector();                               // Destructor

        void print( int opt );                      // Print the class

        inline
        int get_size()                              // Return size of vector
        { return velts; }
        void set_name( string name );               // Set the name of the vector
        string get_name();                          // Get the name of the vector
        void set( int i, double val );              // Set i-th element
        double get( int i );                        // Get i-th element
        int set_data( int N, double* v );           // Set vcols and vmem
        inline
        double* get_data()                          // Return vmem
        { return vmem; }
        void set_constant( double val );            // Set whole vector to val
        void set_random();                          // Set whole vector to random values

        void scale( double val );                   // Scale the vector
        double inner_product( HPCvector& v );       // Inner product
        HPCvector operator+( HPCvector& v );        // Add v and current vector
        HPCvector operator+=( HPCvector& v );       // Add v to current vector
        HPCvector operator-( HPCvector& v );        // Subtract v from current vector
        HPCvector operator-=( HPCvector& v );       // Subtract v from current vector

    protected:

    private:
        // Defined on 2/4/2025
        void        initialize();                   // Initialize the vector
        int         allocate();                     // Deal with vmem

        string      vname;                          // Optional vector name
        double*     vmem;                           // N single memory block
        int         velts;                          // Number of elements
};

#endif  /* H_HPCvector */


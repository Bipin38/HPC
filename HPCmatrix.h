/***************************************************************************** 
 *
 * HPCmatrix class header
 *
 * Craig C. Douglas
 * History:
 *      Sun Feb  1 10:03:01 MST 2026    ccd     home
 *      Tue Feb  3 15:19:41 MST 2026    ccd     home
 *      Tue Feb 10 15:26:43 MST 2026    ccd     home
 *
 *****************************************************************************/

#ifndef H_HPCmatrix
#define H_HPCmatrix

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <math.h>
#include "HPCvector.h"

using namespace std;


// HPCmatrix definition

class HPCmatrix {
    public:
        // Defined on 2/4/2025
        HPCmatrix();                                // Basic constructor
        HPCmatrix( int N, int M );                  // Constructor with number of rows/columns
        HPCmatrix( string name, int N, int M );     // Constructor with number of rows/columns
        HPCmatrix( string name,                     // Named constructor for subset
                   HPCmatrix& m0,                   //   Original matrix
                   int N, int M,                    //   Subset rows and columns
                   int frow, int fcol );            //   Statting from (frow,fcol)
        HPCmatrix( const HPCmatrix& mc );           // Copy
        ~HPCmatrix();                               // Destructor

        void print( int opt );                      // Print the class

        void set_debugging( int val );              // Turn on/off debugging information
        void set_name( string name );               // Set the name of the matrix
        string get_name();                          // Get the name of the matrix
        double* get_rowptr( int i );                // Return a pointer to row i
        void set( int i, int j, double val );       // Set (i,j) element
        double get( int i, int j );                 // Get (i,j) element
        void set_constant( double val );            // Create an all constant matrix
        void set_random();                          // Create a random valued matrix
        void set_spd();                             // Create a symmetric, positive definite matrix
        HPCvector get_column( int c );              // Create a column vector
        HPCvector get_row( int r );                 // Create a column vector

        HPCmatrix& operator+=( const HPCmatrix& B );// Add B to current matrix
        inline friend HPCmatrix operator+(          // A + B
                            const HPCmatrix& A,
                            const HPCmatrix& B )
        { HPCmatrix C = A; C += B; return C; }
        HPCmatrix& operator-=( const HPCmatrix& B );// Subtract B from current matrix
        inline friend HPCmatrix operator-(          // A - B
                            const HPCmatrix& A,
                            const HPCmatrix& B )
        { HPCmatrix C = A; C -= B; return C; }
        HPCvector* operator*( HPCvector& x );       // y = Ax
        HPCmatrix* operator*( HPCmatrix& B );       // AB

    protected:

    private:
        // Defined on 2/4/2025
        void        initialize();                   // Initialize the matrix
        int         allocate();                     // Deal with mmem and mm

        string      mname;                          // Optional matrix name
        int         msubset;                        // 1 a subset, 0 not a subset
        double*     mmem;                           // N*M single memory block
        double**    mm;                             // mm[i][j] into mmem
        int         mrows;                          // Number of rows
        int         mcols;                          // Number of columns
};

#endif  /* H_HPCmatrix */

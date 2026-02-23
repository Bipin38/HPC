/***************************************************************************** 
 *
 * C++ version of the HPCmatrix class
 *
 * Craig C. Douglas
 * History:
 *      Mon Oct 27 20:05:17 MDT 2025    ccd     home
 *      Tue Feb  3 15:19:41 MST 2026    ccd     home
 *      Tue Feb 10 15:26:43 MST 2026    ccd     home
 *
 *****************************************************************************/


/***************************************************************************** 
 *
 * Class specific #include's and global variables
 *
 *****************************************************************************/

#include "HPCmatrix.h"
#include <omp.h>



/***************************************************************************** 
 *
 * Class specific #include's and global variables
 *
 *****************************************************************************/

int  lpcm_debugging = 0;            // Off 0, on anything else


/***************************************************************************** 
 *
 * Constructor with no arguments
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      A new HPCmatrix with all fields set to refer to an empty matrix.
 *
 *****************************************************************************/

HPCmatrix::HPCmatrix()
{
    if ( lpcm_debugging )
        cout << "HPCmatrix() called" << endl;

    HPCmatrix::initialize();
};


/***************************************************************************** 
 *
 * Constructor with number of rows and columns
 *
 *  Argument(s) Modified?   Description
 *      N           No          Number of rows.
 *      M           No          Number of columns.
 *
 *  Returns:
 *      A new NxM HPCmatrix
 *
 *****************************************************************************/

HPCmatrix::HPCmatrix( int N, int M )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix(int N,int m) called" << endl;

    HPCmatrix::initialize();
    mrows = N;
    mcols = M;
    HPCmatrix::allocate();
};


/***************************************************************************** 
 *
 * Constructor with name and number of rows and columns
 *
 *  Argument(s) Modified?   Description
 *      name        No          Matrix name.
 *      N           No          Number of rows.
 *      M           No          Number of columns.
 *
 *  Returns:
 *      A new NxM HPCmatrix
 *
 *****************************************************************************/

HPCmatrix::HPCmatrix( string name, int N, int M )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix(string name,int N,int m) called" << endl;

    HPCmatrix::initialize();
    mname = name;
    mrows = N;
    mcols = M;
    HPCmatrix::allocate();
};


/***************************************************************************** 
 *
 * Constructor with number of rows and columns
 *
 *  Argument(s) Modified?   Description
 *      name        No          Matrix name.
 *      N           No          Number of rows.
 *      M           No          Number of columns.
 *      m0          No          Original matrix.
 *      frow        No          Starting row.
 *      fcol        No          Starting column.
 *
 *  Returns:
 *      A new NxM HPCmatrix that is a subset of m0.
 *
 *****************************************************************************/

HPCmatrix::HPCmatrix( string name, HPCmatrix& m0, int N, int M, int frow,
                      int fcol )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix(submatrix creation) called" << endl;

    HPCmatrix::initialize();
    mname   = name;
    mrows   = N;
    mcols   = M;
    msubset = 1;

    // Create new mmem and mm vectors without allocating anything
    mmem = m0.mmem;
    for( int i = 0 ; i < N ; i++ )
        mm[i] = m0.mm[frow+i] + fcol;
};


/***************************************************************************** 
 *
 * Destructor
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

HPCmatrix::~HPCmatrix()
{
    if ( lpcm_debugging )
        cout << "~HPCmatrix() called for " << mname << endl;

    // Check if a submatrix before deleting memory
    if ( msubset == 0 )
    {   if ( mmem != NULL )
            delete mmem;
        if ( mm != NULL )
            delete mm;
    }

    // Scalar variables
    mname   = "";
    mrows   = 0;
    mcols   = 0;
    msubset = 0;
    mm      = NULL;
    mmem    = NULL;
};

/***************************************************************************** 
 *
 * Copy constructor
 *
 *  Argument(s) Modified?   Description
 *      mc          No          An existing CVSCell
 *
 *  Returns:
 *      A new HPCmatrix that is a copy of CVSCell c.
 *
 *****************************************************************************/

HPCmatrix::HPCmatrix( const HPCmatrix& mc )
{
    int     NM  = mc.mrows * mc.mcols;
    double* mp  = mmem;
    double* mcp = mc.mmem;

    if ( lpcm_debugging )
        cout << "HPCmatrix(HPCmatrix& mc) called" << endl;

    // Scalar variables
    mname   = mc.mname;
    mrows   = mc.mrows;
    mcols   = mc.mcols;
    msubset = mc.msubset;

    // Allocate memory and copy the matrix
    if ( HPCmatrix::allocate() == 0 )
    {
        memcpy( mmem, mc.mmem, NM * sizeof(double) );
    }
    else if ( lpcm_debugging )
        cout << "allocate failed" << endl;
};

/***************************************************************************** 
 *
 * Initialize HPCmatrix to be empty
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::initialize()
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::initialize() called" << endl;

    // Default internal values
    mname   = "unnamed";
    mmem    = NULL;
    mm      = NULL;
    mrows   = 0;
    mcols   = 0;
    msubset = 0;
    lpcm_debugging = 0;
};


/***************************************************************************** 
 *
 * Allocate memory
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      0 if everything worked and 1 on failure.
 *
 *****************************************************************************/

int HPCmatrix::allocate()
{
    int     NM = mrows * mcols;

    if ( lpcm_debugging )
        cout << "HPCmatrix::allocate() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return 1;
    }

    // Allocate all of the matrix as one block
    mmem = new double[NM];
    if ( mmem == NULL )
    {   if ( lpcm_debugging )
            cout << "Failed to allocate mmem" << endl;
        return 1;
    }

    // Create a vector of row pointers into mmem
    mm = new double*[mrows];
    if ( mm == NULL )
    {   if ( lpcm_debugging )
            cout << "Failed to allocate mm" << endl;
        delete mmem;
        return 1;
    }
    mm[0] = mmem;
    for( int i = 1 ; i < mrows ; i++ )
        mm[i] = mm[i-1] + mcols;

    // All done successfully
    return 0;
}


/***************************************************************************** 
 *
 * Print the matrix in a suitable format for Matlab
 *
 *  Argument(s) Modified?   Description
 *      opt         No          0 for just the scalar variable and 1 otherwise
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::print( int opt )
{
    int     save = lpcm_debugging;

    if ( lpcm_debugging )
        cout << "HPCmatrix::print() called" << endl;

    // Print scalar information
    cout << "mrows = " << mrows << ";" << endl;
    cout << "mcols = " << mcols << ";" << endl;
    cout << mname;

    // Optionally print matrix values
    lpcm_debugging = 0;
    if ( opt == 1 )
    {   cout << " = [" << endl;
        for( int i = 0 ; i < mrows ; i++ )
        {   cout << HPCmatrix::get( i, 0 );
            for( int j = 1 ; j < mcols ; j++ )
                cout << ", " << HPCmatrix::get( i, j );
            if ( i < mrows - 1 )
               cout << ";" << endl;
        }
        cout << " ];" << endl;
    }
    else
        cout << endl;

    // Reset lpcm_debugging
    lpcm_debugging = save;
};


/***************************************************************************** 
 *
 * Set the lpcm_debugging variable
 *
 *  Argument(s) Modified?   Description
 *      val         No          New value
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set_debugging( int val )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::set_debugging() called" << endl;

    lpcm_debugging = val;
};


/***************************************************************************** 
 *
 * Set the name of the matrix
 *
 *  Argument(s) Modified?   Description
 *      name        No          New name
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set_name( string name )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::set_name() called" << endl;

    if ( name == "" )
        mname = "unnamed";
    else
        mname = name;
};


/***************************************************************************** 
 *
 * Get the name of the matrix
 *
 *  Argument(s) Modified?   Description
 *      name        No          New name
 *
 *  Returns:
 *      The matrix name
 *
 *****************************************************************************/

string HPCmatrix::get_name()
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::get_name() called" << endl;

        return mname;
};


/***************************************************************************** 
 *
 * Get a pointer to row i
 *
 *  Argument(s) Modified?   Description
 *      i           No          Which row
 *
 *  Returns:
 *      The pointer to row i
 *
 *****************************************************************************/

double* HPCmatrix::get_rowptr( int i )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::get_name() called" << endl;

    // See if there is anything to be done
    if ( i < 0 || i >= mrows )
    {   if ( lpcm_debugging )
            cout << "i out of range" << endl;
        return NULL;
    }

    return mm[i];
};


/***************************************************************************** 
 *
 * Set the (i,j) element of the matrix
 *
 *  Argument(s) Modified?   Description
 *      i           No          Row i
 *      j           No          Row j
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set( int i, int j, double val )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::set() called" << endl;

    // See if there is anything to be done
    if ( i < 0 || i >= mrows || j < 0 || j >= mcols )
        return;

    mm[i][j] = val;
};


/***************************************************************************** 
 *
 * Get the (i,j) element of the matrix
 *
 *  Argument(s) Modified?   Description
 *      i           No          Row i
 *      j           No          Row j
 *
 *  Returns:
 *      The [i][j] element
 *
 *****************************************************************************/

double HPCmatrix::get( int i, int j )
{
    if ( lpcm_debugging )
        cout << "HPCmatrix::get() called" << endl;

    // See if there is anything to be done
    if ( i < 0 || i >= mrows || j < 0 || j >= mcols )
        return 0.0;

    return mm[i][j];
};


/***************************************************************************** 
 *
 * Set the whole matrix to a constant
 *
 *  Argument(s) Modified?   Description
 *      val         No          The constant
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set_constant( double val )
{
    int     NM = mrows * mcols;
    double* mp = mmem;

    if ( lpcm_debugging )
        cout << "HPCmatrix::set_constant() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return;
    }

    // Fill in the matrix
    for( int i = 0 ; i < NM ; i++ )
        *mp++ = val;
};


/***************************************************************************** 
 *
 * Set the whole matrix to random values
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set_random()
{
    int     NM = mrows * mcols;
    double* mp = mmem;

    if ( lpcm_debugging )
        cout << "HPCmatrix::set_random() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return;
    }

    // Fill in the vector
    for( int i = 0 ; i < NM ; i++ )
        *mp++ = ((double) rand() / (RAND_MAX));
};


/***************************************************************************** 
 *
 * Create a column vector
 *
 *  Argument(s) Modified?   Description
 *      c           No          Column c
 *
 *  Returns:
 *      The c-th column in the matrix
 *
 *****************************************************************************/

HPCvector HPCmatrix::get_column( int c )
{
    HPCvector empty;

    if ( lpcm_debugging )
        cout << "HPCmatrix::get_column() called" << endl;
    
    // See if there is anything to be done
    if ( mcols <= 0 || mrows <= 0 )
    {   if ( lpcm_debugging )
            cout << "mcols or mrows <= 0" << endl;
        return empty;
    }
    if ( c < 0 || c >= mcols )
    {   if ( lpcm_debugging )
            cout << "c is out of range";
        return empty;
    }

    // Fill in col
    HPCvector col( mrows );

    #pragma omp parallel for
    for( int i = 0 ; i < mrows ; i++ )
        col.set( i, mm[i][c] );

    // All done
    return col;
};


/***************************************************************************** 
 *
 * Create a row vector
 *
 *  Argument(s) Modified?   Description
 *      r           No          Row i
 *
 *  Returns:
 *      The r-th row in the matrix
 *
 *****************************************************************************/

HPCvector HPCmatrix::get_row( int r )
{
    HPCvector empty;

    if ( lpcm_debugging )
        cout << "HPCmatrix::get_row() called" << endl;
    
    // See if there is anything to be done
    if ( mcols <= 0 || mrows <= 0 )
    {   if ( lpcm_debugging )
            cout << "mcols or mrows <= 0" << endl;
        return empty;
    }
    if ( r < 0 || r >= mrows )
    {   if ( lpcm_debugging )
            cout << "r is out of range";
        return empty;
    }

    // Create row
    HPCvector row( mcols );

    #pragma omp parallel for
    for( int i = 0 ; i < mcols ; i++ )
        row.set( i, mm[r][i] );

    // All done
    return row;
};


/***************************************************************************** 
 *
 * Create a symmetric, positive definite matrix
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCmatrix::set_spd()
{
    int         NM = mrows * mcols;

    if ( lpcm_debugging )
        cout << "HPCmatrix::set_spd() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return;
    }


    // First, create a random nonpositive matrix
    double     sum;
    HPCmatrix::set_random();

    #pragma omp parallel for
    for( int i = 0 ; i < mrows ; i++ )
    {   for( int j = 0 ; j < mcols ; j++ )
            mm[i][j] = -mm[i][j];
        mm[i][i] = 0.0;
    }

    // Second, make it symmetric and positive definite
    #pragma omp parallel for private(sum)
    for( int i = 0 ; i < mrows ; i++ )
    {   for( int j = 0 ; j < i ; j++ )
            mm[i][j] = mm[j][i];
        sum = 0.0;
        for( int j = 0 ; j < mcols ; j++ )
            sum += mm[i][j];
        mm[i][i] = - sum;
    }

};


/***************************************************************************** 
 *
 * Return the current matrix + B
 *
 *  Argument(s) Modified?   Description
 *      B           No          Another matrix
 *
 *  Returns:
 *      current matrix + B
 *
 *****************************************************************************/

HPCmatrix& HPCmatrix::operator+=( const HPCmatrix& B )
{
    int         NM = mrows * mcols;
    int         NMB = B.mrows * B.mcols;
    double*     mp = mmem;
    double*     mpb = B.mmem;

    if ( lpcm_debugging )
        cout << "HPCmatrix::operator+() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return *this;
    }
    if ( NMB <= 0 ) {
        if ( lpcm_debugging )
            cout << "B.mrows*B.mcols <= 0" << endl;
        return *this;
    }

    // Fill in the matrix
    #pragma omp parallel for
    for( int i = 0 ; i < NM ; i++ )
        *mp++ += *mpb++;

    // All done
    return *this;
};


/***************************************************************************** 
 *
 * Return the current matrix - B
 *
 *  Argument(s) Modified?   Description
 *      B           No          Another matrix
 *
 *  Returns:
 *      current matrix - B
 *
 *****************************************************************************/

HPCmatrix& HPCmatrix::operator-=( const HPCmatrix& B )
{
    int         NM = mrows * mcols;
    int         NMB = B.mrows * B.mcols;
    double*     mp = mmem;
    double*     mpb = B.mmem;

    if ( lpcm_debugging )
        cout << "HPCmatrix::operator+() called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 ) {
        if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return *this;
    }
    if ( NMB <= 0 ) {
        if ( lpcm_debugging )
            cout << "B.mrows*B.mcols <= 0" << endl;
        return *this;
    }

    // Fill in the matrix
    #pragma omp parallel for
    for( int i = 0 ; i < NM ; i++ )
        *mp++ -= *mpb++;

    // All done
    return *this;
};


/***************************************************************************** 
 *
 * Compute y = Ax, where x and y are vectors
 *
 *  Argument(s) Modified?   Description
 *      x           No          Another matrix
 *
 *  Returns:
 *      current matrix - B
 *
 *****************************************************************************/

HPCvector* HPCmatrix::operator*( HPCvector& x )
{
    int         NM = mrows * mcols;
    int         xelts = x.get_size();
    HPCvector*  empty = new HPCvector( 0 );

    if ( lpcm_debugging )
        cout << "HPCmatrix::operator*(HPCvecor x) called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 )
    {   if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return empty;
    }
    if ( xelts != mcols )
    {   if ( lpcm_debugging )
            cout << "incompatible sizes" << endl;
        return empty;
    }

    // Compute matrix-vector product
    HPCvector*  y = new HPCvector( mrows );
    double      sum;
    double* x_data = x.get_data();

    for( int i = 0 ; i < mrows ; i++ )
    {   
        double sum = 0.0;
        double* current_row = mm[i]; 
        for( int j = 0 ; j < mcols ; j++ ) {
            sum += current_row[j] * x_data[j]; 
        }
        y->set( i, sum );
    }

    // All done
    return y;
};


/***************************************************************************** 
 *
 * Compute AB, where A and B are matrices
 *
 *  Argument(s) Modified?   Description
 *      B           No          Another matrix
 *
 *  Returns:
 *      Product AB
 *
 *****************************************************************************/

HPCmatrix* HPCmatrix::operator*( HPCmatrix& B )
{
    int         NM = mrows * mcols;
    int         NMB = B.mrows * B.mcols;
    HPCmatrix*  empty = new HPCmatrix( 0, 0 );

    if ( lpcm_debugging )
        cout << "HPCmatrix::operator*(HPCmatrix B) called" << endl;

    // See if there is anything to be done
    if ( NM <= 0 )
    {   if ( lpcm_debugging )
            cout << "mrows*mcols <= 0" << endl;
        return empty;
    }
    if ( NMB <= 0 )
    {   if ( lpcm_debugging )
            cout << "B.mrows*B.mcols <= 0" << endl;
        return empty;
    }
    if ( mcols != B.mrows )
    {   if ( lpcm_debugging )
            cout << "incompatible sizes" << endl;
        return empty;
    }

    // Compute matrix-vector product
    HPCmatrix*  C = new HPCmatrix( mrows, B.mcols );

    C->set_constant( 0.0 );
    #pragma omp parallel for
    for( int i = 0; i < mrows; i++ ) {
        for( int k = 0; k < B.mrows; k++ ) {
            double a_ik = mm[i][k];
            for( int j = 0; j < B.mcols; j++ ) {
                C->mm[i][j] += a_ik * B.mm[k][j]; 
            }
        }
    }
    // All done
    return C;
};

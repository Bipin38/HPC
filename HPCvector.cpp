/***************************************************************************** 
 *
 * C++ version of the HPCvector class
 *
 * Craig C. Douglas
 * History:
 *      Tue Feb  3 10:43:02 MST 2026    ccd     home
 *
 *****************************************************************************/


/***************************************************************************** 
 *
 * Class specific #include's and global variables
 *
 *****************************************************************************/

#include "HPCvector.h"

static int      lpcv_debugging = 0;         // Set to 0 when timing


/***************************************************************************** 
 *
 * Constructor with no arguments
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      A new HPCvector with all fields set to refer to an empty vector.
 *
 *****************************************************************************/

HPCvector::HPCvector()
{
    if ( lpcv_debugging )
        cout << "HPCvector() called" << endl;

    HPCvector::initialize();
};


/***************************************************************************** 
 *
 * Constructor with number of columns
 *
 *  Argument(s) Modified?   Description
 *      N           No          Number of columns.
 *
 *  Returns:
 *      A new N HPCvector
 *
 *****************************************************************************/

HPCvector::HPCvector( int N )
{
    if ( lpcv_debugging )
        cout << "HPCvector(int N) called" << endl;

    HPCvector::initialize();
    velts = N;
    HPCvector::allocate();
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

HPCvector::~HPCvector()
{
    if ( lpcv_debugging )
        cout << "~HPCvector() called for " << vname << endl;

    // Allocated memory
    if ( vmem != NULL )
    {   delete vmem;
        vmem = NULL;
    }

    // Scalar variables
    vname = "";
    velts = 0;
};

/***************************************************************************** 
 *
 * Copy constructor
 *
 *  Argument(s) Modified?   Description
 *      vc          No          An existing CVSCell
 *
 *  Returns:
 *      A new HPCvector that is a copy of CVSCell c.
 *
 *****************************************************************************/

HPCvector::HPCvector( const HPCvector& vc )
{
    int     N = vc.velts;
    double* vp  = vmem;
    double* vcp = vc.vmem;

    if ( lpcv_debugging )
        cout << "HPCvector(HPCvector& vc) called" << endl;

    // Scalar variables
    vname = vc.vname;
    velts = vc.velts;

    // Allocate memory and copy the vector
    if ( HPCvector::allocate() == 0 )
        for( int i = 0 ; i < N ; i++ )
            *vp++ = *vcp++;
};


/***************************************************************************** 
 *
 * Initialize HPCvector to be empty
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::initialize()
{
    if ( lpcv_debugging )
        cout << "HPCvector::initialize() called" << endl;

    // Default internal values
    vname = "unnamed";
    vmem  = NULL;
    velts = 0;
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

int HPCvector::allocate()
{
    int     N = velts;

    if ( lpcv_debugging )
        cout << "HPCvector::allocate() called" << endl;

    // See if there is anything to be done
    if ( N <= 0 ) {
        if ( lpcv_debugging )
            cout << "velts <= 0" << endl;
        return 1;
    }

    // Allocate all of the vector as one block
    vmem = new double[N];
    if ( vmem == NULL )
    {   if ( lpcv_debugging )
            cout << "Failed to allocate mmem" << endl;
        return 1;
    }

    // All done successfully
    return 0;
}


/***************************************************************************** 
 *
 * Print the vector in a suitable format for Matlab
 *
 *  Argument(s) Modified?   Description
 *      opt         No          0 for just the scalar variable and 1 otherwise
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::print( int opt )
{
    int     save = lpcv_debugging;

    if ( lpcv_debugging )
        cout << "HPCvector::print() called" << endl;

    // Print scalar information
    cout << "velts = " << velts << ";" << endl;
    cout << vname;

    // Optionally print vector values
    lpcv_debugging = 0;
    if ( opt == 1 )
    {   cout << " = [" << endl;
        for( int i = 1 ; i < velts ; i++ )
        {   cout << vmem[i];
            if ( i < velts - 1 )
               cout << " ;" << endl;
        }
        cout << " ];" << endl;
    }
    else
        cout << endl;

    // Reset lpcv_debugging
    lpcv_debugging = save;
};


/***************************************************************************** 
 *
 * Set the name of the vector
 *
 *  Argument(s) Modified?   Description
 *      name        No          New name
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::set_name( string name )
{
    if ( lpcv_debugging )
        cout << "HPCvector::set_name() called" << endl;

    if ( name == "" )
        vname = "unnamed";
    else
        vname = name;
};


/***************************************************************************** 
 *
 * Get the name of the vector
 *
 *  Argument(s) Modified?   Description
 *      name        No          New name
 *
 *  Returns:
 *      The vector name
 *
 *****************************************************************************/

string HPCvector::get_name()
{
    if ( lpcv_debugging )
        cout << "HPCvector::get_name() called" << endl;

        return vname;
};


/***************************************************************************** 
 *
 * Set the i-th element of the vector
 *
 *  Argument(s) Modified?   Description
 *      i           No          Element i
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::set( int i, double val )
{
    if ( lpcv_debugging )
        cout << "HPCvector::set() called" << endl;

    // See if there is anything to be done
    if ( i < 0 || i >= velts )
        return;

    vmem[i] = val;
};


/***************************************************************************** 
 *
 * Get the i-th element of the vector
 *
 *  Argument(s) Modified?   Description
 *      i           No          Element i
 *
 *  Returns:
 *      The [i][j] element
 *
 *****************************************************************************/

double HPCvector::get( int i )
{
    if ( lpcv_debugging )
        cout << "HPCvector::get() called" << endl;

    // See if there is anything to be done
    if ( i < 0 || i >= velts )
        return 0.0;

    return vmem[i];
};


/***************************************************************************** 
 *
 * Set the whole vector to a constant
 *
 *  Argument(s) Modified?   Description
 *      val         No          The constant
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::set_constant( double val )
{
    int     N = velts;
    double* vp = vmem;

    if ( lpcv_debugging )
        cout << "HPCvector::set_constant() called" << endl;

    // See if there is anything to be done
    if ( N <= 0 ) {
        if ( lpcv_debugging )
            cout << "velts <= 0" << endl;
        return;
    }

    // Fill in the vector
    for( int i = 0 ; i < N ; i++ )
        *vp++ = val;
};


/***************************************************************************** 
 *
 * Set the whole vector to random values
 *
 *  Arguments:
 *      None
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::set_random()
{
    int     N = velts;
    double* vp = vmem;

    if ( lpcv_debugging )
        cout << "HPCvector::set_random() called" << endl;

    // See if there is anything to be done
    if ( N <= 0 ) {
        if ( lpcv_debugging )
            cout << "velts <= 0" << endl;
        return;
    }

    // Fill in the vector
    for( int i = 0 ; i < N ; i++ )
        *vp++ = ((double) rand() / (RAND_MAX));
};


/***************************************************************************** 
 *
 *  Scale the vector
 *
 *  Argument(s) Modified?   Description
 *      val         No          Scaling factor
 *
 *  Returns:
 *      Nothing
 *
 *****************************************************************************/

void HPCvector::scale( double val )
{
    int     N = velts;
    double* vp = vmem;

    if ( lpcv_debugging )
        cout << "HPCvector::scale(double val) called" << endl;

    // See if there is anything to be done
    if ( N <= 0 ) {
        if ( lpcv_debugging )
            cout << "velts <= 0" << endl;
        return;
    }

    // Scale the vector
    for( int i = 0 ; i < N ; i++ )
        *vp++ *= val;
};


/***************************************************************************** 
 *
 * Compute the inner product of v with this vector
 *
 *  Argument(s) Modified?   Description
 *      v           No          Another N vector
 *
 *  Returns:
 *      vmem^T * v
 *
 *****************************************************************************/

double HPCvector::inner_product( HPCvector& v )
{
    int       N = velts;
    double    d = 0.0;

    if ( lpcv_debugging )
        cout << "HPCvector::inner_product(double& v) called" << endl;

    // See if there is anything to be done
    if ( velts != v.velts )
        return d;

    for( int i = 0 ; i < N ; i++ )
        d += v.vmem[i] * vmem[i];

    // All done
    return d;
};


/***************************************************************************** 
 *
 * Add v and current vector
 *
 *  Argument(s) Modified?   Description
 *      v           No          Another N vector
 *
 *  Returns:
 *      vmem + v
 *
 *****************************************************************************/

HPCvector HPCvector::operator+( HPCvector& v )
{
    int       N = velts;
    HPCvector sum = v;

    if ( lpcv_debugging )
        cout << "HPCvector::operator+(HPCvector& v) called" << endl;

    // See if there is anything to be done
    if ( velts != v.velts )
        return sum;

    for( int i = 0 ; i < N ; i++ )
        sum.vmem[i] += vmem[i];

    // All done
    return sum;
};


/***************************************************************************** 
 *
 * Add v to current vector
 *
 *  Argument(s) Modified?   Description
 *      v           No          Another N vector
 *
 *  Returns:
 *      vmem + v
 *
 *****************************************************************************/

HPCvector HPCvector::operator+=( HPCvector& v )
{
    int       N = velts;

    if ( lpcv_debugging )
        cout << "HPCvector::operator+(HPCvector& v) called" << endl;

    // See if there is anything to be done
    if ( velts != v.velts )
        return *this;

    for( int i = 0 ; i < N ; i++ )
        vmem[i] += v.vmem[i];

    // All done
    return *this;
};





/***************************************************************************** 
 *
 * Subtract v from current vector
 *
 *  Argument(s) Modified?   Description
 *      v           No          Another N vector
 *
 *  Returns:
 *      vmem - v
 *
 *****************************************************************************/

HPCvector HPCvector::operator-( HPCvector& v )
{
    int       N = velts;
    HPCvector sum = v;

    if ( lpcv_debugging )
        cout << "HPCvector::operator+(HPCvector& v) called" << endl;

    // See if there is anything to be done
    if ( velts != v.velts )
        return sum;

    for( int i = 0 ; i < N ; i++ )
        sum.vmem[i] -= vmem[i];

    // All done
    return sum;
};


/***************************************************************************** 
 *
 * Subtract v from current vector
 *
 *  Argument(s) Modified?   Description
 *      v           No          Another N vector
 *
 *  Returns:
 *      vmem - v
 *
 *****************************************************************************/

HPCvector HPCvector::operator-=( HPCvector& v )
{
    int       N = velts;

    if ( lpcv_debugging )
        cout << "HPCvector::operator+(HPCvector& v) called" << endl;

    // See if there is anything to be done
    if ( velts != v.velts )
        return *this;

    for( int i = 0 ; i < N ; i++ )
        vmem[i] -= v.vmem[i];

    // All done
    return *this;
};




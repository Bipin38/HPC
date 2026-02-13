/***************************************************************************** 
 *
 * Testing program for HPCmatrix.h/cpp files
 *
 * Craig C. Douglas
 * History:
 *      Sun Feb  1 16:33:21 MST 2026    ccd     home
 *      Tue Feb 10 15:26:43 MST 2026    ccd     home
 *
 *****************************************************************************/


/***************************************************************************** 
 *
 * Class specific #include's and global variables
 *
 *****************************************************************************/

#include "HPCmatrix.h"
#include "Stopwatch.h"


/***************************************************************************** 
 *
 * Test the constructors
 *
 *****************************************************************************/

void test_constructors()
{
    // 1st HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "m1" << endl;
    cout << "     Create an empty HPCmatrix" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   m1;
    m1.print( 0 );

    // 2nd HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "m2" << endl;
    cout << "     Create an all 1 3x4 HPCmatrix" << endl;
    cout << "     Name it m2" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   m2( 3, 4 );
    m2.set_name( "m2" );
    m2.set_constant( 1.0 );
    m2.print( 1 );

    // 3rd HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "m3" << endl;
    cout << "     m3 = m2" << endl;
    cout << "     Name it m3" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   m3 = m2;
    m3.set_name( "m3" );
    m3.print( 1 );
    m2.print( 1 );

    // 4th HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "m4" << endl;
    cout << "     m4 is a 5x5 random matrix" << endl;
    cout << "     m5 is a 2x3 submatrix of m4" << endl;
    cout << "     Name it m4" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   m4( "m4", 5, 5 );
    m4.set_random();
    m4.print( 1 );
    HPCmatrix   m5( "m5", m4, 2, 3, 1, 2 );
    m5.print( 1 );

};


/***************************************************************************** 
 *
 * Test the set and get functions
 *
 *****************************************************************************/

void test_setget()
{
    // 1st set/get HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "sg1" << endl;
    cout << "     Create a 1x5 HPCmatrix" << endl;
    cout << "     Change element 2 to 1.0" << endl;
    cout << "     Get element 3" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   sg1( 1, 5 );
    double      e;
    sg1.set_name( "sg1" );
    sg1.set_random();
    sg1.print( 1 );
    sg1.set( 0, 2, 1.0 );
    sg1.print( 1 );
    e = sg1.get( 0, 3 );
    cout << e << endl;

    // 2nd set/get HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "sg2" << endl;
    cout << "     Create a 3x4 random HPCmatrix" << endl;
    cout << "     Get row 1 and column 2" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   sg2( 3, 4 );
    sg2.set_name( "sg2" );
    sg2.set_random();
    sg2.print( 1 );
    HPCvector   sg2vr = sg2.get_row( 1 );
    sg2vr.set_name( "sg2 row 1" );
    sg2vr.print( 1 );
    HPCvector   sg2vc = sg2.get_column( 2 );
    sg2vc.set_name( "sg2 column 2" );
    sg2vc.print( 1 );

    // 3rd set/get HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "sg3" << endl;
    cout << "     Create a 4x4 SPD HPCmatrix" << endl;
    cout << "     Get row 1 and column 2" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   sg3( 4, 4 );
    sg3.set_name( "sg3" );
    sg3.set_spd();
    sg3.print( 1 );

};


/***************************************************************************** 
 *
 * Test the arithmetic functions
 *
 *****************************************************************************/

void test_aithmetic()
{
    // 1st arithmetic HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "a1" << endl;
    cout << "     Create 3 3x3 HPCmatrix: a1, a2, a3" << endl;
    cout << "     v1 and a1 are all 1.0's" << endl;
    cout << "     v2 and a2 are all 2.0's" << endl;
    cout << "     Compute (v1,v2)" << endl;
    cout << "     a2 becomes a2 += a1" << endl;
    cout << "     a3 = a1 + a2" << endl;
    cout << "----------------------------------------" << endl;

    HPCvector   v1( 5 );
    v1.set_name( "v1" );
    v1.set_constant( 1.0 );
    v1.print( 1 );
    HPCvector   v2( 5 );
    v1.set_name( "v2" );
    v2.set_constant( 2.0 );
    v2.print( 1 );
    double      dip = v1.inner_product( v2 );
    cout << "(v1,v2) = " << dip << endl;

    HPCmatrix   a1( 3, 3 );
    a1.set_name( "a1" );
    a1.set_constant( 1.0 );
    a1.print( 1 );

    HPCmatrix   a2( 3, 3 );
    a2.set_name( "a2" );
    a2.set_constant( 2.0 );
    a2 += a1;
    a2.print( 1 );

    HPCmatrix   a3 = a1 + a2;
    a3.set_name( "a3" );
    a3.print( 1 );

    // 2nd arithmetic HPCmatrix
    cout << "----------------------------------------" << endl;
    cout << "a4" << endl;
    cout << "     Create a 4x5 HPCmatrix a4" << endl;
    cout << "     Create a 5x4 HPCmatrix a5" << endl;
    cout << "     a4vy = a4 * x" << endl;
    cout << "     a6 = a4 * a5" << endl;
    cout << "----------------------------------------" << endl;

    HPCmatrix   a4( 4, 5 );
    a4.set_name( "a4" );
    a4.set_random();
    a4.print( 1 );
    HPCvector   a4vx( 5 );
    a4vx.set_name( "a4vx" );
    a4vx.set_constant( 1.0 );
    a4vx.print( 1 );
    HPCvector*  a4vy;
    a4vy = a4 * a4vx;
    a4vy->set_name( "a4vy" );
    a4vy->print( 1 );

    HPCmatrix   a5( 5, 4 );
    a5.set_name( "a5" );
    a5.set_random();
    a5.print( 1 );
    HPCmatrix*  a6;
    a6 = a4 * a5;
    a6->set_name( "a6" );
    a6->print( 1 );

};


/***************************************************************************** 
 *
 * Time the arithmetic functions
 *
 *****************************************************************************/

void time_aithmetic( int tsize )
{
    int         nreps = 5;

    HPCvector   t1v( tsize );
    t1v.set_name( "t1v" );
    t1v.set_random();

    HPCmatrix   t1( tsize, tsize );
    t1.set_name( "t1" );
    t1.set_random();
    HPCmatrix   t2( tsize, tsize );
    t1.set_name( "t2" );
    t1.set_random();
    HPCmatrix*  t3;
    t1.set_name( "t3" );
    t1.set_constant( 0.0 );

    // Run it once without timing
    t3 = t1 * t2;

    // Now time nreps times and average the time elapsed
    Stopwatch   sw;
    for( int i = 0 ; i < nreps ; i++ )
        t3 = t1 * t2;
    double seconds = sw.elapsed_seconds() / nreps;
    cout << "tsize = " << tsize << ", average elapsed time in seconds: "
         << seconds << "s" << std::endl;
};


/***************************************************************************** 
 *
 * Main program
 *
 *****************************************************************************/

int main( int argc, char* argv[] )
{
//  test_constructors();
//  test_setget();
//  test_aithmetic();
    time_aithmetic( 10 );
    time_aithmetic( 100 );
    time_aithmetic( 200 );
    time_aithmetic( 400 );
    time_aithmetic( 1000 );
};

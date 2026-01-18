program dusty

!The converted dusty deck to Fortran 90
!Luis Santana

integer, parameter :: MAXDIM = 50

integer, dimension(MAXDIM) :: IA
integer :: N
real (kind=8), dimension(MAXDIM) :: AV, BV, CV
real (kind=8), dimension(MAXDIM, MAXDIM) ::  OP, ID, AM, BM, CM, DM
real (kind=8) :: check, BOT, TOP, HOLDA, HOLDB, TRACE3
real (kind=4) :: start, finish
real (kind=8) :: seed

real (kind=8) :: wall, cpu
double precision trig
external trig

interface
        real(kind = 8) function conrand(seed)
          real(kind=8) :: seed
        end function conrand
end interface

interface
        real(kind=8) function walltime()
        end function walltime
end interface

N = MAXDIM

!call cpu_time(start)

wall = walltime()
cpu = cputime()

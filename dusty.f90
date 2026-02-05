program dusty
        IMPLICIT NONE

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

        !Other variables that will be used
        integer :: i, j, k, ival
        real(kind=4) :: sum

        real (kind=8) :: wall, cpu

        !Optimization Variables
        logical :: is_pos


        !Call to trig

        interface
                real(kind=8) function trig(i,j)
                        integer :: i, j
                end function trig
        end interface

        !Call to conrand
        interface
                real(kind = 8) function conrand(seed)
                real(kind=8) :: seed
        end function conrand
end interface

!call to walltime and cputime
interface
        real(kind=8) function walltime()
        end function walltime
end interface

interface 
        real(kind=8) function cputime()
        end function cputime
end interface

N = MAXDIM

!call cpu_time(start)

wall = walltime()
cpu = cputime()

seed = 1.0D0

!Loop 10 series -- Filling Arrays
do i = 1, N
AV(i) = bessel_jn(0, dble((conrand(seed) * & 
        (-1)**(mod(int(10*conrand(seed)),N)))))
end do

do i = 1, N
BV(i) = bessel_jn(1, dble((conrand(seed) * &
        (-1)**(mod(int(10*conrand(seed)),N)))))
end do

check = 0.0
do i = 1, N
ival = N
check = check + AV(i) * BV(i)
call idcheck(ival, check, AV, BV, ID)
end do

!Compute |AV><BV|

do i = 1, N
do j = 1, N
call idcheck(N, check, AV, BV, ID)
if ( check > 0.5 ) then
        OP(i,j) = AV(i) * BV(j) / BV(i)
else
        OP(i,j) = AV(j) * BV(i) / BV(j)
endif
end do
IA(I) = i
end do

do i = 1, N
do j = 0, i, 8
IA(I) = mod(mod(i+j, N),N)+1
end do
end do

!Loop 20

do i = 1, N
call idcheck(N,check,AV,BV,ID)
CV(IA(I)) = (AV(IA(I)) + BV(IA(I))) / check
end do

!Loop 30

do i = 2, N
call idcheck(N,check,AV,BV,ID)
AV(i) = AV(i-1) * BV(i) + CV(i)
end do



!Third Optimization 
#ifndef OPTION_5
!Original
!Loop 40

do i = 1, N
call idcheck(N, check, AV,BV,ID)
do j = 1, N
if ( check > 0.5) then
        BOT = OP(i,j)
        TOP = AV(j) * BV(j)
        HOLDA = AV(j)
        AV(j) = BV(j) + CV(j) / (TOP-BOT) * ID(i,i)
        BV(j) = HOLDA + CV(j) / (TOP-BOT) * ID(j,j)
        AM(i,j) = AV(j) * trig(IA(i), IA(j))
        BM(i,j) = BV(j) * trig(IA(j), IA(i))
else
        BOT = OP(i,j)
        TOP = AV(j) * BV(j)
        HOLDA = AV(j)
        AV(j) = BV(j) - CV(j) / (TOP-BOT) * ID(j,j)
        BV(j) = HOLDA - CV(j) / (TOP-BOT) * ID(i,i)
        AM(i,j) = AV(j) / trig(IA(i),IA(j))
        BM(i,j) = BV(j) / trig(IA(j),IA(i))
end if
end do
end do



#else
do i = 1, N

call idcheck(N, check, AV, BV, ID)

is_pos = (check > 0.5)

do j = 1, N

BOT   = OP(i,j)
TOP   = AV(j) * BV(j)
HOLDA = AV(j)

if (is_pos) then
        AV(j) = BV(j) + CV(j) / (TOP - BOT) * ID(i,i)
        BV(j) = HOLDA + CV(j) / (TOP - BOT) * ID(j,j)

        AM(i,j) = AV(j) * trig(IA(i), IA(j))
        BM(i,j) = BV(j) * trig(IA(j), IA(i))

else
        AV(j) = BV(j) - CV(j) / (TOP - BOT) * ID(j,j)
        BV(j) = HOLDA - CV(j) / (TOP - BOT) * ID(i,i)

        AM(i,j) = AV(j) / trig(IA(i), IA(j))
        BM(i,j) = BV(j) / trig(IA(j), IA(i))

end if

end do
end do
#endif

!Loop 50

do i = 1,N
do j = 1,N
CM(i,j) = 0.0
do k = 1,N
if ( i < j) then
        CM(i,j) = CM(i,j) - AM(i,k) * BM(k,j) / check
else
        CM(i,j) = CM(i,j) + AM(i,k) * BM(k,j) / check
end if
end do
end do
end do

!Loop 60

do i = 1, N
do j = 1, N
sum = 0.0
do k = 1, N
sum = sum + CM(i,k) * AM (j,k)
end do
DM(i,j) = sum
end do
end do

!Optimization Four - Loop redundancy elimination
#ifndef OPTION_7
!Original
do i = 1, N
do j = 1, N
CM(i,j) = DM(i,j)
end do
end do

#else
CM = DM
#endif


!Fifth Optimization - Loop Jamming

#ifndef OPTION_9
!Loop 70

do i = 1, N
do j = 1, N
sum = 0.0
do k = 1, N
sum = sum - CM(i,k) * BM (j,k)
end do
DM(i,j) = sum
end do
end do

HOLDA = abs(AM(1,1))
HOLDB = abs(BM(1,1))
do i = 1, N
do j = 1, N
HOLDA = max(HOLDA,abs(AM(i,j)))
HOLDB = max(HOLDB,abs(BM(i,j)))
end do
end do


#else
HOLDA = abs(AM(1,1))
HOLDB = abs(BM(1,1))
do i = 1, N
do j = 1, N
sum = 0.0
do k = 1, N
sum = sum - CM(i,k) * BM(j,k)
end do
DM(i,j) = sum
! Fused operations:
HOLDA = max(HOLDA, abs(AM(i,j)))
HOLDB = max(HOLDB, abs(BM(i,j)))
end do
end do
#endif

TRACE3 = 0.0

!Loop 80

do i = 1, N
TRACE3 = TRACE3 + (AM(IA(i),IA(i)) + BM(IA(i),IA(i)) &
        - DM(IA(i),IA(i))) / (HOLDA * HOLDB)
end do

cpu = cputime() - cpu
wall = walltime() - wall

print *, 'Final trace = ', trace3, ' and IDCHECK ', check
print *, '-- RUNTIME -> ', cpu, ' seconds'      

end program

!trig function
real(kind=8) function trig (i,j)
        implicit none

        integer :: i, j
        real(kind=8) :: x, y, z
        real(kind=4) :: pi
        pi = acos(-1.0)
        x = dble(i) - dble(j)
        y = dble(i) + dble(j)
        z = exp ( sin(sqrt(x**2+y**2)*pi  ) )
        trig = x + y + log10(abs(1+z+(x*y*z)))/ (abs(x)+abs(y))
        return
end function trig

!idcheck subroutine
subroutine idcheck(N, check, AV, BV, ID)
        implicit none

        real(kind=8) :: AV(*), BV(*), ID(N,*)
        real(kind=8) :: l2
        real(kind=8) :: check, check2
        real(kind=8) :: a, b, c, d

        !Optimization variables
        !First
        real(kind=8) :: cos_term(N), sin_term(N)
        real(kind=4) :: pi
        !Second
        real(8) :: prod_AiBj, prod_AjBi
        integer :: ij_sum, case_num, start_case,N_blocks4, N_blocks8, block

        !Other variables
        integer :: N, i, j, k 


        !First attempt at optimization - Pre-computing pi, cos, and sin !!!!!!!!!!!!
#ifndef OPTION_1
        !original        !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        do i = 1, N
        do j = 1, N
        if(i == j) then
                if (( AV(i) < 0 ) .and. ( BV(j) < 0)) then
                        ID(i,j) = 1.0
                elseif (( AV(i) < 0 ) .and. ( BV(j) > 0 )) then
                        ID(i,j) = -1.0
                elseif (( AV(i) > 0 ) .and. ( BV(j) < 0 )) then
                        ID(i,j) = -1.0
                else
                        ID(i,j) = 1.0
                end if
        elseif ( i /= j) then
                ID(i,j) = cos(check+2.0*i*acos(-1.0)/N)+ &
                        2.0*sin(check+2.0*j*acos(-1.0)/N)
        end if
        end do
        end do
        !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
#else
        !Precomputing pi
        pi = acos(-1.0)

        !precomputing cosine and sin terms
        do i = 1,N
        cos_term(i) = cos(check + 2.0*i*pi/N)
        sin_term(i) = 2.0*sin(check + 2.0*i*pi/N)
        end do

        !Filling Matrix
        do i = 1, N
        do j = 1, N
        if(i == j) then
                if (( AV(i) < 0 ) .and. ( BV(j) < 0)) then
                        ID(i,j) = 1.0
                elseif (( AV(i) < 0 ) .and. ( BV(j) > 0 )) then
                        ID(i,j) = -1.0
                elseif (( AV(i) > 0 ) .and. ( BV(j) < 0 )) then
                        ID(i,j) = -1.0
                else
                        ID(i,j) = 1.0
                end if
        else
                ! Off-diagonal: use precomputed values
                ID(i,j) = cos_term(i) + sin_term(j)
        end if
        end do
        end do
#endif

        l2 = 0.0
        do i = 1, N
        l2 = l2 + AV(i)**2
        end do

        l2 = sqrt(l2)
        do i = 1, N
        AV(i) = AV(i) / l2
        end do

        l2 = 0.0
        do i = 1, N
        l2 = l2 + BV(i)**2
        end do

        l2 = sqrt(l2)
        do i = 1, N
        BV(i) = BV(i) / l2
        end do

        !Second Optimization attempt - Another CSE
#ifndef OPTION_3
        ! Original !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        a = 0.0D0
        b = 0.0D0
        c = 0.0D0
        d = 0.0D0
        do i = 1, N
        do j = 1, N
        do k = 1, N
        select case (int(mod(i+j+k, 4)+1))
        case (1)
                a = a + AV(i) * BV(j) * ID(j,k)
                check = check + a
        case (2)
                b = b + AV(j) * BV(i) * ID(k,j)
                check = check - b
        case (3)
                c = c - AV(i) * BV(j) * ID(k,j)
                check = sqrt(b**2 + c**2)
        case (4)
                d = d - AV(j) * BV(i) * ID(j,k)
                check2 = a + b + c + d
        end select
        end do
        end do
        end do

        !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
#else
        a = 0.0D0
        b = 0.0D0
        c = 0.0D0
        d = 0.0D0

        do i = 1, N
        do j = 1, N
        prod_AiBj = AV(i) * BV(j)
        prod_AjBi = AV(j) * BV(i)

        ij_sum = i + j
        start_case = mod(ij_sum + 1, 4) + 1

        ! Process 8 k-values at a time (2 complete cycles)
        N_blocks8 = N / 8

        ! Use computed GOTO for zero-overhead dispatch
        goto (100, 200, 300, 400), start_case

        100   continue  ! Pattern [1,2,3,4] repeated twice
        do block = 0, N_blocks8 - 1
        k = block * 8 + 1
        ! First cycle
        a = a + prod_AiBj * ID(j, k)
        check = check + a
        b = b + prod_AjBi * ID(k+1, j)
        check = check - b
        c = c - prod_AiBj * ID(k+2, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+3)
        check2 = a + b + c + d
        ! Second cycle
        a = a + prod_AiBj * ID(j, k+4)
        check = check + a
        b = b + prod_AjBi * ID(k+5, j)
        check = check - b
        c = c - prod_AiBj * ID(k+6, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+7)
        check2 = a + b + c + d
        end do
        goto 500

        200   continue  ! Pattern [2,3,4,1] repeated twice
        do block = 0, N_blocks8 - 1
        k = block * 8 + 1
        ! First cycle
        b = b + prod_AjBi * ID(k, j)
        check = check - b
        c = c - prod_AiBj * ID(k+1, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+2)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+3)
        check = check + a
        ! Second cycle
        b = b + prod_AjBi * ID(k+4, j)
        check = check - b
        c = c - prod_AiBj * ID(k+5, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+6)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+7)
        check = check + a
        end do
        goto 500

        300   continue  ! Pattern [3,4,1,2] repeated twice
        do block = 0, N_blocks8 - 1
        k = block * 8 + 1
        ! First cycle
        c = c - prod_AiBj * ID(k, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+1)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+2)
        check = check + a
        b = b + prod_AjBi * ID(k+3, j)
        check = check - b
        ! Second cycle
        c = c - prod_AiBj * ID(k+4, j)
        check = sqrt(b**2 + c**2)
        d = d - prod_AjBi * ID(j, k+5)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+6)
        check = check + a
        b = b + prod_AjBi * ID(k+7, j)
        check = check - b
        end do
        goto 500

        400   continue  ! Pattern [4,1,2,3] repeated twice
        do block = 0, N_blocks8 - 1
        k = block * 8 + 1
        ! First cycle
        d = d - prod_AjBi * ID(j, k)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+1)
        check = check + a
        b = b + prod_AjBi * ID(k+2, j)
        check = check - b
        c = c - prod_AiBj * ID(k+3, j)
        check = sqrt(b**2 + c**2)
        ! Second cycle
        d = d - prod_AjBi * ID(j, k+4)
        check2 = a + b + c + d
        a = a + prod_AiBj * ID(j, k+5)
        check = check + a
        b = b + prod_AjBi * ID(k+6, j)
        check = check - b
        c = c - prod_AiBj * ID(k+7, j)
        check = sqrt(b**2 + c**2)
        end do
        goto 500

        500   continue  ! Handle remaining k (up to 7 values)

        ! First handle any remaining blocks of 4
        N_blocks4 = N / 4
        do block = N_blocks8 * 2, N_blocks4 - 1
        k = block * 4 + 1

        if (start_case == 1) then
                a = a + prod_AiBj * ID(j, k)
                check = check + a
                b = b + prod_AjBi * ID(k+1, j)
                check = check - b
                c = c - prod_AiBj * ID(k+2, j)
                check = sqrt(b**2 + c**2)
                d = d - prod_AjBi * ID(j, k+3)
                check2 = a + b + c + d
        else if (start_case == 2) then
                b = b + prod_AjBi * ID(k, j)
                check = check - b
                c = c - prod_AiBj * ID(k+1, j)
                check = sqrt(b**2 + c**2)
                d = d - prod_AjBi * ID(j, k+2)
                check2 = a + b + c + d
                a = a + prod_AiBj * ID(j, k+3)
                check = check + a
        else if (start_case == 3) then
                c = c - prod_AiBj * ID(k, j)
                check = sqrt(b**2 + c**2)
                d = d - prod_AjBi * ID(j, k+1)
                check2 = a + b + c + d
                a = a + prod_AiBj * ID(j, k+2)
                check = check + a
                b = b + prod_AjBi * ID(k+3, j)
                check = check - b
        else
                d = d - prod_AjBi * ID(j, k)
                check2 = a + b + c + d
                a = a + prod_AiBj * ID(j, k+1)
                check = check + a
                b = b + prod_AjBi * ID(k+2, j)
                check = check - b
                c = c - prod_AiBj * ID(k+3, j)
                check = sqrt(b**2 + c**2)
        end if
        end do

        ! Then handle final 0-3 iterations
        do k = N_blocks4 * 4 + 1, N
        case_num = mod(ij_sum + k, 4) + 1
        if (case_num == 1) then
                a = a + prod_AiBj * ID(j,k)
                check = check + a
        else if (case_num == 2) then
                b = b + prod_AjBi * ID(k,j)
                check = check - b
        else if (case_num == 3) then
                c = c - prod_AiBj * ID(k,j)
                check = sqrt(b**2 + c**2)
        else
                d = d - prod_AjBi * ID(j,k)
                check2 = a + b + c + d
        end if
        end do

        end do
        end do

#endif

        check = min(abs(check2), abs(check)) / max(abs(check2), abs(check))

        return
end subroutine

!Function to generate a squence of random numbers
real (kind=8) function conrand(seed)
        implicit none

        real(kind=8) :: seed
        real(kind=8) :: a, m
        real(kind=8) :: temp
        a = 16807.0D0
        m = 2147483647.0D0
        temp = a*seed
        seed = temp - m * int(temp/m)
        conrand = seed / m
        return
end function conrand

#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	double t1 = MPI_Wtime();
	MPI_Init(&argc, &argv);

	int rank;
	int size;
	double leftBound, rightBound, interval;
	double total=0;
	int trapezoids;
	double minTime=0;
	double maxTime=0;
	double averageTime=0;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	if (rank==0)
	{
		//double minTime=0;
		//double maxTime=0;
		//double averageTime=0;
		if (argc !=4)
		{
			printf("arguement error");
			return(1);
		}
		printf("%d, %d, %d\n", atoi(argv[1]), atoi(argv[2]), atoi(argv[3]));
		leftBound=atoi(argv[1]);
		rightBound=atoi(argv[2]);
		trapezoids=atoi(argv[3]);
		interval=rightBound-leftBound;
		if (size==1)
		{
			double slice=interval/trapezoids;
			for (double i=leftBound; i<rightBound; i+=slice)
        		{
                		total+=(((i*i)+((i+slice)*(i+slice)))*slice)/2;
        		}
			double t2=MPI_Wtime();
			double time=t2-t1;
			printf("With n = %d trapezoids. Integral from %.3f to %.3f ~ %.6f\nIt took %.6f seconds\n",trapezoids,leftBound,rightBound,total,time);
			MPI_Finalize();
			return 0;
		}
	}
	MPI_Bcast(&leftBound,1,MPI_DOUBLE,0,MPI_COMM_WORLD);
	MPI_Bcast(&rightBound,1,MPI_DOUBLE,0,MPI_COMM_WORLD);
	MPI_Bcast(&interval,1,MPI_DOUBLE,0,MPI_COMM_WORLD);
	MPI_Bcast(&trapezoids,1,MPI_DOUBLE,0,MPI_COMM_WORLD);

	double pLeftBound, pRightBound, pInterval, pSlice, pTotal;
	int pTrapezoids;
	pInterval=(interval/size);
	pLeftBound=leftBound+rank*pInterval;
	pRightBound=pLeftBound+pInterval;
	pTrapezoids=trapezoids/size;
	pSlice=pInterval/(pTrapezoids);
	//printf("I am rank %d, i am checking from %.3f to %.3f with %d trapezoids. Space is %f, but my space is %f, slice is %f\n", rank, pLeftBound, pRightBound, pTrapezoids, pInterval, pLeftBound-pRightBound, pSlice);

	for (double i=pLeftBound; i<=pRightBound; i+=pSlice)
	{
		if (i+pSlice>=pRightBound)
		{
			//printf("Ended on %f > %f\n", i, i+pSlice);
		}
		if (i+pSlice <= pRightBound)
		{
			pTotal+=(((i*i)+((i+pSlice)*(i+pSlice)))*pSlice)/2; 
		}	
	}
	MPI_Reduce(&pTotal, &total, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
	if (rank==0)
	{
                printf("With n = %d trapezoids, our estimate of the integral\nfrom %.3f to %.3f + %e\n",trapezoids,leftBound,rightBound,total);
	}
	double t2=MPI_Wtime();
	double time=t2-t1;
	MPI_Reduce(&time, &minTime, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
	MPI_Reduce(&time, &maxTime, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
	MPI_Reduce(&time, &averageTime, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
	if (rank==0)
	{
		printf("Among %d processes, the runtime statistics are:\nMin: %.6fs Max: %.6fs Avg: %.6fs\n",size,minTime,maxTime,averageTime/size);
	}
	//printf("Process %d took %.6f seconds.\n", rank, time);
	MPI_Finalize();
	return 0;
}

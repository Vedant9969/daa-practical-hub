// Assignment 18: Job Sequencing with Deadlines (Greedy)
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job
{
    int id, deadline, profit;
};

int main()
{
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;
    vector<Job> jobs(n);
    cout << "Enter deadline and profit of each job:\n";
    for (int i = 0; i < n; i++)
    {
        jobs[i].id = i + 1;
        cin >> jobs[i].deadline >> jobs[i].profit;
    }

    sort(jobs.begin(), jobs.end(), [](const Job &a, const Job &b)
         { return a.profit > b.profit; });

    int maxD = 0;
    for (auto &j : jobs)
        maxD = max(maxD, j.deadline);

    vector<int> slot(maxD + 1, 0); // slot[t] = job id scheduled at time slot t (0 = free)
    int total = 0, count = 0;
    for (auto &j : jobs)
        for (int t = min(maxD, j.deadline); t >= 1; t--) // latest free slot on or before deadline
            if (slot[t] == 0)
            {
                slot[t] = j.id;
                total += j.profit;
                count++;
                break;
            }

    cout << "\nSchedule:\n";
    for (int t = 1; t <= maxD; t++)
        cout << "  Slot " << t << ": " << (slot[t] ? "Job " + to_string(slot[t]) : "free") << "\n";
    cout << "Jobs scheduled = " << count << "\nMaximum total profit = " << total << "\n";
    cout << "\nTime: O(n^2) (O(n log n) with Disjoint Set)   Space: O(maxDeadline)\n";
    return 0;
}

/*
Input format: Number of jobs, deadline and profit of each job.
Sample input:
5
2 100
1 19
2 27
1 25
3 15
*/

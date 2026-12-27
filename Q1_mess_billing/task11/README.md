# Task 11: Timing both layouts

Each bill computation is run 10 times on 1,000, 10,000 and 100,000 generated records and the mean is reported using `clock()`. Very small times are near the resolution of `clock()`, so treat the smallest size with caution.
Both versions search the list of students linearly for each record, so that shared cost can hide part of the layout difference. See the ratio column in your own run.

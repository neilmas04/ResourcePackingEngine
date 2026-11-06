USE resource_packing_db;

-- 1. Insert allocation mapping (using exact valid columns)
INSERT INTO allocation (node_id, workload_id) 
VALUES ('node_1', 'wl_101');

-- 2. Update workload state in workload table
UPDATE workload 
SET status = 'ALLOCATED' 
WHERE workload_id = 'wl_101';

-- 3. Write transaction log record
INSERT INTO txn_log (alloc_id, action, old_state, new_state) 
VALUES (1, 'ALLOCATE', 'PENDING', 'ALLOCATED');

-- 4. View your updated allocation table
SELECT * FROM allocation;
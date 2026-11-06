USE resource_packing_db;

-- Insert Mock Virtual Nodes
INSERT INTO node (node_id, rack_id, cpu_total, ram_total, bw_total, cpu_free, ram_free, status) 
VALUES 
('node_1', 'rack_A', 16.0, 64.0, 1000.0, 16.0, 64.0, 'ACTIVE'),
('node_2', 'rack_A', 8.0, 32.0, 1000.0, 8.0, 32.0, 'ACTIVE');

-- Insert Mock Workloads
INSERT INTO workload (workload_id, name, cpu_req, ram_req, ipc_tag, status) 
VALUES 
('wl_101', 'web_service', 4.0, 16.0, 'none', 'PENDING'),
('wl_102', 'db_service', 2.0, 32.0, 'rack_A', 'PENDING');

-- Verify Insertion
SELECT * FROM node;
SELECT * FROM workload;
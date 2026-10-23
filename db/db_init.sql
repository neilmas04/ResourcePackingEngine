-- Create Database
CREATE DATABASE IF NOT EXISTS resource_packing_db;
USE resource_packing_db;

-- 1. Virtual Node Table (Managed by E2 & E4)
CREATE TABLE node (
    node_id VARCHAR(50) PRIMARY KEY,
    rack_id VARCHAR(50) NOT NULL,
    cpu_total FLOAT NOT NULL,
    ram_total FLOAT NOT NULL,
    bw_total FLOAT NOT NULL,
    cpu_free FLOAT NOT NULL,
    ram_free FLOAT NOT NULL,
    status VARCHAR(20) DEFAULT 'ACTIVE'
);

-- 2. Workload Manifest Table (Managed by E1 & E4)
CREATE TABLE workload (
    workload_id VARCHAR(50) PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    cpu_req FLOAT NOT NULL,
    ram_req FLOAT NOT NULL,
    ipc_tag VARCHAR(50),
    status VARCHAR(20) DEFAULT 'PENDING'
);

-- 3. Allocation Record Table (Immutable Ledger)
CREATE TABLE allocation (
    alloc_id INT AUTO_INCREMENT PRIMARY KEY,
    workload_id VARCHAR(50) NOT NULL,
    node_id VARCHAR(50) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (workload_id) REFERENCES workload(workload_id) ON DELETE CASCADE,
    FOREIGN KEY (node_id) REFERENCES node(node_id) ON DELETE CASCADE
);

-- 4. IPC Dependency Link Table (Managed by E3)
CREATE TABLE ipc_link (
    link_id INT AUTO_INCREMENT PRIMARY KEY,
    workload_a VARCHAR(50) NOT NULL,
    workload_b VARCHAR(50) NOT NULL,
    FOREIGN KEY (workload_a) REFERENCES workload(workload_id),
    FOREIGN KEY (workload_b) REFERENCES workload(workload_id)
);

-- 5. Transaction Log Table (Audit History)
CREATE TABLE txn_log (
    log_id INT AUTO_INCREMENT PRIMARY KEY,
    alloc_id INT,
    action VARCHAR(50) NOT NULL,
    old_state VARCHAR(50),
    new_state VARCHAR(50),
    ts TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (alloc_id) REFERENCES allocation(alloc_id) ON DELETE SET NULL
);